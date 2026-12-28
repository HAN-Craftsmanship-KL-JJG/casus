#!/bin/sh
# Connects Beszel, pgAdmin and ICDE to Pocket ID.
# Safe to run again: it makes what is missing, and sets the access rules again.
set -eu

POCKET_ID=http://pocket-id:1411
BESZEL=http://beszel:8090
PUBLIC_POCKET_ID=https://auth.icde.nl
BESZEL_REDIRECT=https://monitor.icde.nl/api/oauth2-redirect
PGADMIN_REDIRECT=https://db.icde.nl/oauth2/authorize
# OAuth2 Proxy logs in to all ICDE sites with one client, see docs/login.md.
ICDE_REDIRECTS="https://icde.nl/oauth2/callback https://prd.icde.nl/oauth2/callback"
ICDE_REDIRECTS="$ICDE_REDIRECTS https://dev.icde.nl/oauth2/callback"
SOCKET=/beszel_socket/beszel.sock

# Reads one text field from a JSON answer.
field() {
	sed -n "s/.*\"$1\":\"\([^\"]*\)\".*/\1/p"
}

json() {
	curl --silent --show-error --header 'Content-Type: application/json' "$@"
}

echo 'Waiting for Pocket ID and Beszel.'
until curl --silent --fail --output /dev/null "$POCKET_ID/healthz" &&
	curl --silent --fail --output /dev/null "$BESZEL/api/health"
do
	sleep 2
done

# Pocket ID: register a client, with its secret from .env.
# At every run, set its name and callback addresses, and let only the groups below log in with it.
# Arguments: id, name, callback addresses separated by spaces, secret.
client() {
	callbacks=$(printf '"%s",' $3)
	settings="\"name\":\"$2\",\"callbackURLs\":[${callbacks%,}],\"isGroupRestricted\":true"
	status=$(json --output /dev/null --write-out '%{http_code}' \
		--header "X-API-KEY: $POCKET_ID_API_KEY" --request POST "$POCKET_ID/api/admin/clients" \
		--data "{\"id\":\"$1\",$settings}")
	case "$status" in
	201)
		json --fail --output /dev/null \
			--header "X-API-KEY: $POCKET_ID_API_KEY" \
			--request POST "$POCKET_ID/api/admin/clients/$1/secrets" \
			--data "{\"secret\":\"$4\"}"
		echo "Pocket ID: client $1 made."
		;;
	409)
		json --fail --output /dev/null \
			--header "X-API-KEY: $POCKET_ID_API_KEY" \
			--request PUT "$POCKET_ID/api/admin/clients/$1" --data "{$settings}"
		echo "Pocket ID: client $1 is already there, its settings are updated."
		;;
	*)
		echo "Pocket ID: making the client $1 failed with status $status." >&2
		exit 1
		;;
	esac
}

client beszel Beszel "$BESZEL_REDIRECT" "$BESZEL_OIDC_SECRET"
client pgadmin pgAdmin "$PGADMIN_REDIRECT" "$PGADMIN_OIDC_SECRET"
client icde ICDE "$ICDE_REDIRECTS" "$ICDE_OIDC_SECRET"

# Pocket ID: make a group, and set the clients that its members may log in to.
# Arguments: name, display name, client ids separated by spaces.
group() {
	status=$(json --output /dev/null --write-out '%{http_code}' \
		--header "X-API-KEY: $POCKET_ID_API_KEY" --request POST "$POCKET_ID/api/admin/user-groups" \
		--data "{\"name\":\"$1\",\"friendlyName\":\"$2\"}")
	case "$status" in
	201) echo "Pocket ID: group $1 made." ;;
	409) echo "Pocket ID: group $1 is already there." ;;
	*)
		echo "Pocket ID: making the group $1 failed with status $status." >&2
		exit 1
		;;
	esac
	group_id=$(json --fail --header "X-API-KEY: $POCKET_ID_API_KEY" \
		"$POCKET_ID/api/admin/user-groups?search=$1" |
		grep -o "\"id\":\"[^\"]*\",\"friendlyName\":\"[^\"]*\",\"name\":\"$1\"" | cut -d '"' -f 4)
	clients=$(printf '"%s",' $3)
	json --fail --output /dev/null --header "X-API-KEY: $POCKET_ID_API_KEY" \
		--request PUT "$POCKET_ID/api/admin/user-groups/$group_id/allowed-clients" \
		--data "{\"clientIds\":[${clients%,}]}"
	echo "Pocket ID: members of $1 may log in to: $3."
}

# Who may log in to what. docs/server.md explains the groups.
# The first four are the roles in ICDE, see docs/login.md.
# Their names are also in api/src/rest/access.cpp.
group course-developer "Course developer" "icde"
group programme-coordinator "Programme coordinator" "icde"
group functional-administrator "Functional administrator" "icde"
group guest Guest "icde"
group developers Developers "icde beszel pgadmin"

# Pocket ID: mark every email address as verified.
# Beszel refuses an unverified address, and there is no mail server to verify one.
users=$(json --fail --header "X-API-KEY: $POCKET_ID_API_KEY" "$POCKET_ID/api/admin/users")
for id in $(echo "$users" | grep -o '"id":"[^"]*","username"' | cut -d '"' -f 4); do
	user=$(json --fail --header "X-API-KEY: $POCKET_ID_API_KEY" "$POCKET_ID/api/admin/users/$id")
	case "$user" in
	*'"email":null'*) ;;
	*'"emailVerified":false'*)
		echo "$user" | sed 's/"emailVerified":false/"emailVerified":true/' |
			json --fail --output /dev/null --header "X-API-KEY: $POCKET_ID_API_KEY" \
				--request PUT "$POCKET_ID/api/admin/users/$id" --data @-
		echo "Pocket ID: email address of account $id marked as verified."
		;;
	esac
done

# Beszel: log in as the admin, who is also the superuser.
login="{\"identity\":\"$BESZEL_ADMIN_EMAIL\",\"password\":\"$BESZEL_ADMIN_PASSWORD\"}"
superuser=$(json --fail --request POST --data "$login" \
	"$BESZEL/api/collections/_superusers/auth-with-password" | field token)
admin=$(json --fail --request POST --data "$login" \
	"$BESZEL/api/collections/users/auth-with-password")
token=$(echo "$admin" | field token)
admin_id=$(echo "$admin" | field id)

# Beszel: add Pocket ID as the login provider.
provider="{\"name\":\"oidc\",\"displayName\":\"Pocket ID\",\"pkce\":true,
	\"clientId\":\"beszel\",\"clientSecret\":\"$BESZEL_OIDC_SECRET\",
	\"authURL\":\"$PUBLIC_POCKET_ID/authorize\",
	\"tokenURL\":\"$PUBLIC_POCKET_ID/api/oidc/token\",
	\"userInfoURL\":\"$PUBLIC_POCKET_ID/api/oidc/userinfo\"}"
json --fail --output /dev/null --header "Authorization: $superuser" \
	--request PATCH "$BESZEL/api/collections/users" \
	--data "{\"oauth2\":{\"enabled\":true,\"providers\":[$provider]}}"
echo 'Beszel: login through Pocket ID is set.'

# Beszel: give its public key to the agent.
json --fail --header "Authorization: $token" "$BESZEL/api/beszel/getkey" | field key >/key/hub.pub
echo 'Beszel: key for the agent written.'

# Beszel: add this server as a system, once.
systems=$(json --fail --header "Authorization: $token" \
	"$BESZEL/api/collections/systems/records?fields=host")
case "$systems" in
*"$SOCKET"*)
	echo 'Beszel: the server is already a system.'
	;;
*)
	json --fail --output /dev/null --header "Authorization: $token" \
		--request POST "$BESZEL/api/collections/systems/records" \
		--data "{\"name\":\"icde.nl\",\"host\":\"$SOCKET\",\"port\":\"45876\",\"users\":[\"$admin_id\"]}"
	echo 'Beszel: the server is added as a system.'
	;;
esac
