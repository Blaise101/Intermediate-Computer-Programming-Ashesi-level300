# Logout and account switching fix

## Changes

- Added a right-docked action panel in the shared dashboard header so the **Logout** button remains visible on Admin, Faculty, and Student dashboards at different window sizes.
- Added a confirmation prompt before signing out.
- Clearing the dashboard's session reference and closing the dashboard returns to the still-running login form.
- The login form clears the username/password fields and displays a signed-out message, allowing a different account to sign in without restarting UARMS.
- Closing a dashboard from its title-bar close button also returns to the login screen.

## Files changed

- `VisualStudioProject/UARMS/Source/Forms.cpp`
- `README.md`
- `HOW_TO_RUN.md`

## Apply to an existing checkout

Close Visual Studio, replace `VisualStudioProject/UARMS/Source/Forms.cpp` with the updated file from this package, reopen `VisualStudioProject/UARMS.sln`, select **Debug | x64**, and choose **Build > Rebuild Solution**. The MySQL/MariaDB database and credentials are unchanged.

## Manual verification

1. Sign in as `admin`. Confirm Logout appears in the top-right header.
2. Click Logout and confirm the prompt. Verify the login screen reappears.
3. Sign in as `faculty`, repeat.
4. Sign out and sign in as `student`, repeat.
5. Close the dashboard using the window close button and verify that the login form also reappears.


### C++/CLI form disposal correction

After `ShowDialog` returns, the login handler uses `delete dashboard;` to perform deterministic C++/CLI disposal. Calling `dashboard->Dispose()` directly is not valid for this project declaration and can produce the compiler error that `Dispose` is not a member of `DashboardForm`.
