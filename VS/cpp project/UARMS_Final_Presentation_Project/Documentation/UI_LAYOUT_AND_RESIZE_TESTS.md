# UARMS UI Visibility and Responsive Layout Review

## Why this update was made

The previous Admin dashboard deliberately used a 1 x 1 pixel `TabControl` item size to hide its internal page tabs while the sidebar navigated the pages. That left a thin, clickable strip that looked like a line. It was not a normal visible navigation control and could be mistaken for an overlapping or masked button.

The Faculty grade editor also placed its Save Grade button at a fixed X coordinate and placed data grids and panels using several independent Dock settings. The Student workspace used small/default tab headers and did not provide a visible refresh action on the transcript and fees pages.

## Layout corrections in this revision

- Replaced the dashboard's competing top/fill/bottom docking with a three-row `TableLayoutPanel` shell: header, workspace, and status bar each receive a dedicated row.
- Replaced the Admin workspace's competing sidebar/content docking with a two-column `TableLayoutPanel`.
- Made the Admin page tabs visible (`Overview`, `Record management`, `Academic reports`). The sidebar remains available; there are no hidden 1-pixel clickable tabs.
- Rebuilt the Admin sidebar with fixed logo/profile rows and a scrollable menu row. The navigation list scrolls independently and cannot cover the profile block.
- Replaced fixed-coordinate Admin record/report toolbars with wrapping `FlowLayoutPanel` toolbars, each hosted in a dedicated `TableLayoutPanel` row above its grid.
- Made the Admin Overview card and quick-action rows wrap within the available width and added vertical scrolling to the Overview content.
- Rebuilt Faculty's teaching view using a `TableLayoutPanel`. Section and roster grids each receive a dedicated row, and the grade-entry fields and Save Grade button use a responsive table layout instead of hard-coded screen coordinates. Admin record management and reports also place their toolbars, grids and report note in explicit rows. The Create Login dialog was widened so its Save and Cancel controls have a clear right-side margin at elevated DPI.
- Made Student page tabs explicit and larger. Registration, transcript, and fee pages each use a `TableLayoutPanel` with a reserved toolbar row and a separate fill row for the data grid. The transcript and fee screens now have visible Refresh buttons; the grid can no longer occupy the toolbar row.
- Made the Record Editor use a three-row layout container so its note, scrollable fields, and Save/Cancel footer have reserved space rather than competing dock positions.
- Enabled DPI-aware form scaling and grid scrollbars. Grid column headers can wrap, and the grids can scroll horizontally when a table contains many columns.
- Reduced the dashboard minimum size to 920 x 640 logical pixels so it fits more common desktop displays while still preserving space for the navigation and data grids.

## What this update does not claim

The source has been reviewed and updated to avoid known fixed-position and hidden-tab layout causes. This environment cannot run Windows Forms or Visual Studio, so the actual rendering still has to be confirmed on the target Windows computer after rebuilding this exact revision. Do not mark visual tests as passed until they have been checked on screen.

## Manual visibility and resize test

After rebuilding `Debug | x64`, run the application and use the three demo accounts.

### General shell (all roles)

- [ ] Header shows UARMS, signed-in name/role, and a full-size Logout button.
- [ ] Main content starts below the header; status bar stays at the bottom.
- [ ] No content is hidden behind the header, status bar, or Logout button.
- [ ] Restore the window from maximized and resize it wider/narrower; content reflows and controls remain clickable.
- [ ] Confirm the app does not allow resizing below its 920 x 640 minimum size.

### Admin

- [ ] Sidebar logo and profile blocks remain visible.
- [ ] Long sidebar menu scrolls independently; it does not cover the profile block.
- [ ] `Overview`, `Record management`, and `Academic reports` appear as full-size visible tabs. There is no thin 1-pixel tab strip.
- [ ] Every sidebar item is readable and clickable; scroll the menu rather than expecting all items to fit at once.
- [ ] Add, Edit, Deactivate / delete, Refresh, and Create login appear in the record toolbar. The toolbar occupies a dedicated row above the grid; if controls wrap, both rows are fully visible and the toolbar scroll position is at the top.
- [ ] Report selector, Student number input, and Run report button are visible in their dedicated row above the report grid. If they wrap, all controls remain accessible. The explanatory note occupies its own bottom row.
- [ ] Overview metric cards and quick actions wrap rather than being cut off. Scroll the Overview page vertically if required.
- [ ] Persons grid headers and cells remain readable; horizontal scroll is available for wide tables.

### Faculty

- [ ] My teaching tab is a full-size visible tab.
- [ ] Refresh sections button and its instruction are readable.
- [ ] Sections grid and roster grid each have a visible area and do not cover each other.
- [ ] Grade, Score, Feedback and Save grade controls are all visible in their reserved row.
- [ ] Select a section and student, then verify Save grade is clickable.

### Student

- [ ] Course registration, My transcript, and My fees appear as full-size tabs, not thin lines.
- [ ] Course registration shows Register for selected course and Refresh courses.
- [ ] My transcript shows Refresh transcript.
- [ ] My fees shows Refresh fees.
- [ ] Each grid starts in its own reserved layout row below its toolbar and fills the remaining page area.
- [ ] At no point does a toolbar cover the grid or does the grid cover a toolbar.

### Display scaling

Where Windows offers these scaling options, inspect the app at 100%, 125%, and 150%. Reopen the app after changing the Windows display scaling. Record the actual tests in `FINAL_READINESS_CHECKLIST.md`.

## Expected limitations

The app is a desktop WinForms application. Responsiveness here means the desktop window and controls adapt to supported desktop window sizes and DPI settings. It is not a mobile or browser-based interface. Extremely narrow windows below the 920 x 640 minimum size are intentionally not supported.
