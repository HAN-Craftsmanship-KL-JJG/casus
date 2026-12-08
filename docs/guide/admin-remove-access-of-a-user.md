# Remove access

Only an admin of Pocket ID can do this.

1. In `Administration`, `Users`, click the three dots after the account, then `Disable`.

   ![The menu of an account, with Disable](images/admin-11-disable.png)

2. Click `Disable` to confirm.

   ![The dialog Disable, with the button Disable](images/admin-12-disable-confirm.png)

To keep the account but take away ICDE only, untick the group in the tab `User Groups` instead,
as in [Add a user](admin-add-a-user-to-pocket-id.md).
ICDE checks the account at Pocket ID every 5 minutes, so access ends within 5 minutes.
Beszel and pgAdmin keep a running session until it ends or the user logs out.
