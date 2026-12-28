# Add a user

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

6. Open the tab `User Groups` and tick a group for each role of the user, such as
   `course-developer` or `guest`.
   [Accounts](../server.md#groups) explains the groups.
   Tick `developers` as well for a member of the team.

   ![The tab User Groups, with a list of groups](images/admin-05-groups.png)

7. Click `Save` in the bar at the bottom.

   ![The bar You have unsaved changes, with Save](images/admin-06-groups-save.png)

The account can now log in, but it has no passkey yet.
Continue with [Send a login code](admin-send-a-login-code-to-a-user.md).
