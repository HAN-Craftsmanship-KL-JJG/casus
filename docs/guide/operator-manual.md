# Operator manual

How to log in to ICDE, how to manage accounts, and how to try the API.
A red box and arrow in each screenshot show where to click.

- User of ICDE: [Your first login](#your-first-login), [Log in](#log-in) and
  [Log out](#log-out).
- Admin of Pocket ID: [Add a user](#add-a-user), [Send a login code](#send-a-login-code) and
  [Remove access](#remove-access).
- Developer: [Try the API in Swagger UI](#try-the-api-in-swagger-ui).

The screenshots come from Pocket ID 2.19.2, the version in `infra/compose.yaml`.
[Login](../login.md) explains how the login works, [Server](../server.md#accounts) explains the
groups.

## Add a user

Only an admin of Pocket ID can do this.

1. Open <https://auth.icde.nl> and log in with your passkey.
2. Open `Administration` and click `Users`.

   ![The menu Administration with the item Users](images/admin-01-users-menu.png)

3. Click `Add User`.

   ![The button Add User](images/admin-02-add-user.png)

4. Fill in `Username`, `Email`, `First name` and `Last name`, and click `Save`.
   The server has no mail, so Pocket ID counts the email address as verified.
   Leave `Admin Privileges` off, unless the person manages accounts.

   ![The form Create User, filled in](images/admin-03-user-form.png)

5. In the list `Manage Users`, click the three dots after the new account, then `Edit`.

   ![The menu of an account, with Edit](images/admin-04-edit.png)

6. Open the tab `User Groups` and tick a group.
   Tick `icde` for a user of ICDE, or `developers` for a member of the team.

   ![The tab User Groups, with the group icde](images/admin-05-groups.png)

7. Click `Save` in the bar at the bottom.

   ![The bar You have unsaved changes, with Save](images/admin-06-groups-save.png)

The account can now log in, but it has no passkey yet.
Continue with [Send a login code](#send-a-login-code).

## Send a login code

A login code lets a user log in once without a passkey.
Use it for a new account, and for a user who lost their passkey.

1. In `Administration`, `Users`, click the three dots after the account, then `Login Code`.

   ![The menu of an account, with Login Code](images/admin-07-login-code-menu.png)

2. Open `Expiration` and pick how long the code works, such as `1 day`.

   ![The list Expiration, with 1 day](images/admin-08-login-code-expiry.png)

3. Click `Show Code`.

   ![The button Show Code](images/admin-09-show-code.png)

4. Copy the link under the QR code and send it to the user through a private channel.
   Anyone with the link can log in as that user until the code expires or is used.

   ![The login link under the QR code](images/admin-10-code-link.png)

## Your first login

You got a link from the admin, such as `https://auth.icde.nl/lc/...`.

1. Open the link.
   Pocket ID logs you in once and asks you to make a passkey.
2. Click `Add Passkey` and follow the steps of your browser or phone.
   Do not click `Skip for now`: without a passkey you cannot log in again.

   ![The page Set up your passkey, with Add Passkey](images/user-01-add-passkey.png)

3. Open <https://icde.nl> and [log in](#log-in).

## Log in

1. Open <https://icde.nl>, or <https://dev.icde.nl> for the development version.
   ICDE sends you to Pocket ID.
2. Click `Sign in` and use your passkey.

   ![The page Sign in to ICDE](images/user-02-sign-in.png)

3. The first time, Pocket ID shows what ICDE may read: your email address, your profile and your
   groups.
   Click `Sign in` again.

   ![The page Sign in to ICDE, with the information that ICDE reads](images/user-03-consent.png)

Pocket ID sends you back to ICDE, which shows your name.
If Pocket ID says "You are not allowed to access this service", your account is in no group.
Ask the admin to add you to `icde`.

## Log out

Click `uitloggen` after your name.
ICDE and Pocket ID both log you out, so the next visit asks for your passkey again.

![The ICDE page, with the link uitloggen](images/user-04-logged-in.png)

A session also ends after 12 hours.

## Remove access

Only an admin of Pocket ID can do this.

1. In `Administration`, `Users`, click the three dots after the account, then `Disable`.

   ![The menu of an account, with Disable](images/admin-11-disable.png)

2. Click `Disable` to confirm.

   ![The dialog Disable, with the button Disable](images/admin-12-disable-confirm.png)

To keep the account but take away ICDE only, untick the group in the tab `User Groups` instead,
as in [Add a user](#add-a-user).
ICDE checks the account at Pocket ID every 5 minutes, so access ends within 5 minutes.
Beszel and pgAdmin keep a running session until it ends or the user logs out.

## Try the API in Swagger UI

Swagger UI shows the API contract and can call the API.

| Where | Address |
| --- | --- |
| Production | <https://icde.nl/swagger/> |
| Development | <https://dev.icde.nl/swagger/> |
| A laptop, with `npm run dev` in `web/` | <http://localhost:5173/swagger/> |

On the server, log in to ICDE first.
Swagger UI then sends your login with every call, so you do not need the button `Authorize`.

1. Click the call you want to try, such as `GET /api/opleidingen`.

   ![Swagger UI, with the call GET /api/opleidingen](images/dev-01-swagger-open.png)

2. Click `Try it out`.

   ![The button Try it out](images/dev-02-try-it-out.png)

3. Fill in the parameters, if the call has any, and click `Execute`.

   ![The button Execute](images/dev-03-execute.png)

4. Read the answer under `Response body`.

   ![The answer of the API, under Response body](images/dev-04-response.png)
