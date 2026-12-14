# HANDOFF --- CrossPoint X4 RoundedRaff V8.4 → Mainline Migration

**Repository:** `Zenkjt/crosspoint-reader-calendar-home-X4`\
**Source implementation:** `X4newH`\
**Target branch:** `x4-roundedraff-mainline`\
**Target base:** current upstream `develop`, integrated into the fork's
target branch\
**Device:** Xteink X4 / ESP32-C3\
**Display:** 480 × 800, portrait\
**Working method:** GitHub Web; inspect and edit files in the browser,
commit in small, reviewable steps. Do not assume a local terminal/IDE
workflow.

------------------------------------------------------------------------

## 1. Mission --- the corrected direction

This is a **migration of the completed X4newH implementation onto the
newer mainline architecture**.

-   `X4newH` is the source of the user's implemented behavior, visual
    decisions, and feature requirements.
-   `x4-roundedraff-mainline` is the target branch and must retain the
    newer upstream code as its foundation.
-   The task is to carry forward the relevant X4newH functionality while
    adapting it to the newer mainline APIs and architecture.

This is **not** a clean-room Home redesign, and it is **not** a task to
discard X4newH and recreate only a few visual assets.

It is also **not** a wholesale merge or copy of X4newH onto mainline.
The two codebases have diverged. Every source change must be audited and
then either retained, ported, adapted, or intentionally dropped.

### Source-of-truth hierarchy

1.  **Current target branch source** determines the APIs, architecture,
    and upstream behavior that must remain compatible.
2.  **X4newH source and its history** determine which user-specific
    features and implementation details need to be migrated.
3.  **The V8.4 session handoff and Home rebuild plan** determine
    accepted UI behavior, geometry, and visual requirements.
4.  Simulator output determines whether the migrated implementation
    actually renders correctly.

Do not treat an earlier assistant summary or a tree-level file
difference as proof of what a change does.

------------------------------------------------------------------------

## 2. Branch safety and Git rules

  ---------------------------------------------------------------------------
  Branch                      Role                    Rule
  --------------------------- ----------------------- -----------------------
  `X4newH`                    Source/reference        Preserve; do not
                              implementation          delete, reset, or
                                                      rewrite

  `develop`                   Upstream/fork reference Preserve

  `x4-roundedraff-mainline`   Migration target        All new work happens
                                                      here
  ---------------------------------------------------------------------------

A previous audit recorded upstream `develop` at:

`e204e68605eb474e82049ec7a923ffcfd1b2f378`

Treat that SHA as a historical checkpoint only. Before editing, verify
the **actual current HEAD** of `x4-roundedraff-mainline` and its
relationship to current upstream `develop`.

Do not assume the target branch still points to that SHA. Do not create,
delete, force-push, or rewrite branches without explicit authorization.

### GitHub Web workflow

The user works in GitHub Web. Therefore:

-   Give exact repository paths and browser-edit instructions.
-   Make small commits grouped by coherent feature.
-   Do not require terminal commands as the default workflow.
-   Do not send the whole repository or a replacement ZIP.
-   When code changes are requested, provide only the changed files or
    exact patch content.
-   Do not claim a file was edited, a branch was created, or a commit
    was made unless that action actually happened.

------------------------------------------------------------------------

## 3. Mandatory first phase: complete migration audit

**Do not edit code before this audit is complete.**

The earlier comparison of recursive trees showed many differences
between `X4newH` and `x4-roundedraff-mainline`, but a tree comparison
only identifies different files. It does not establish which changes
were intentional, which are obsolete, or which are already superseded by
upstream.

### 3.1 Establish the true X4newH change set

Inspect the commit history and compare `X4newH` against its actual fork
point/base. Identify:

-   the common ancestor or appropriate base commit;
-   commits unique to `X4newH`;
-   files changed by those commits;
-   the purpose and dependencies of each change.

Do not use the entire difference between current X4newH and current
mainline as a substitute for this audit. That comparison includes
upstream evolution as well as user changes.

### 3.2 Compare each relevant source file against the target

For every changed file, inspect both versions and the relevant history.
Record the result in a migration ledger with these fields:

  Field              Meaning
  ------------------ --------------------------------------------------------
  Path               Exact repository path
  X4newH change      What the source branch changed and why
  Target state       What mainline currently does
  Dependency         APIs, classes, assets, settings, or lifecycle involved
  Decision           KEEP / PORT / ADAPT / DROP
  Migration method   Exact minimal change needed
  Validation         Build, simulator, or behavior check

### 3.3 Decision definitions

-   **KEEP:** A user requirement or asset remains valid and can be
    reused as-is. "Keep" does not mean blindly copying an entire old
    source file.
-   **PORT:** A self-contained feature is absent from mainline and
    should be brought over, with compatibility changes if needed.
-   **ADAPT:** The feature is still required, but the target file/API
    has evolved. Reimplement the behavior against the target
    architecture.
-   **DROP:** The change is obsolete, unrelated, duplicated by upstream,
    unsafe to carry forward, or explicitly no longer desired. Record the
    reason.

The audit must cover **all X4newH-specific changes**, not only the files
already known to affect Home. At minimum, inspect source, configuration,
build files, scripts, assets, and documentation changed by the X4newH
commits. Separate unrelated changes from the RoundedRaff migration
rather than silently losing them.

### 3.4 Known high-priority paths to audit

The earlier recursive-tree comparison identified these paths as
differing or existing only on X4newH. Recheck them against the actual
target HEAD:

-   `src/MappedInputManager.cpp`
-   `src/MappedInputManager.h`
-   `src/activities/ActivityManager.cpp`
-   `src/activities/ActivityManager.h`
-   `src/activities/home/CrashActivity.cpp`
-   `src/activities/home/CrashActivity.h`
-   `src/activities/home/FileBrowserActivity.cpp`
-   `src/activities/home/FileBrowserActivity.h`
-   `src/activities/home/HomeActivity.cpp`
-   `src/activities/home/HomeActivity.h`
-   `src/activities/home/RecentBooksActivity.cpp`
-   `src/activities/home/RecentBooksActivity.h`
-   `src/components/UITheme.cpp`
-   `src/components/UITheme.h`
-   `src/components/UIThemeTokens.h`
-   `src/components/themes/BaseTheme.cpp`
-   `src/components/themes/BaseTheme.h`
-   `src/components/themes/lyra/Lyra3CoversTheme.cpp`
-   `src/components/themes/lyra/Lyra3CoversTheme.h`
-   `src/components/themes/lyra/LyraTheme.cpp`
-   `src/components/themes/lyra/LyraTheme.h`
-   `src/components/themes/roundedraff/RoundedRaffTheme.cpp`
-   `src/components/themes/roundedraff/RoundedRaffTheme.h`
-   `src/components/themes/roundedraff/calendarDigits.h`
-   `src/components/themes/roundedraff/calendarDigits_RoundedRaff_Inter95_Logical.h`
-   `src/network/html/HomePage.html`
-   `src/services/calendar/CalendarData.h`
-   `src/services/calendar/CalendarService.cpp`
-   `src/services/calendar/CalendarService.h`
-   `src/util/PowerButtonClickDetector.h`

Also inspect `main.cpp`, `platformio.ini`, related configuration and any
other files in the actual X4newH commit change set, even if they were
not in the list above.

**Important:** This list is a starting checklist, not a pre-approved
port list. In particular, do not automatically port old Lyra changes,
old activity implementations, or old input classes.

### 3.5 Audit deliverable

Before implementation, produce a concise but complete report:

1.  X4newH fork point and unique commits.
2.  Full changed-file inventory.
3.  KEEP / PORT / ADAPT / DROP ledger with reasons.
4.  Dependency map for features that span multiple files.
5.  Proposed implementation order and commit boundaries.
6.  Any unresolved ambiguity that requires the user's decision.

Only after this report is complete should Pass 1 begin.

------------------------------------------------------------------------

## 4. Migration architecture: preserve mainline, restore X4newH behavior

The target branch's current architecture is authoritative. Do not
replace newer mainline files with older X4newH versions.

### 4.1 Home and theme boundary

The intended behavior remains:

-   HomeActivity owns Home state, navigation, input, recent-book state,
    menu actions, and the data needed by the Home screen.
-   Theme code owns visual rendering.
-   RoundedRaff renders the custom calendar + reading/information card +
    horizontal menu.
-   Other themes retain their current mainline Home appearance.

A Home-specific render contract may be required, but it must be designed
against the **actual current mainline interfaces**. The old
`HomeRenderContext` is a useful source reference, not an instruction to
replace current `BaseTheme` wholesale.

Expected conceptual flow:

``` text
Mainline HomeActivity
    ├── existing Home state and navigation
    ├── existing recent-book and menu/action model
    └── supplies Home render data
                |
          mainline theme API
                |
        +-------+------------------+
        |                          |
   existing themes             RoundedRaff
   retain mainline UI           custom X4 Home UI
```

### 4.2 Strict theme isolation

The new visual must execute only when RoundedRaff is selected.

-   Lyra must retain its current mainline Home.
-   Classic must retain its current mainline Home.
-   Lyra Extended / Lyra 3 Covers must retain their current mainline
    Home.
-   Cover Grid must retain its current mainline behavior.
-   Do not scatter `if (uiTheme == ROUNDEDRAFF)` checks through shared
    Home controller code.
-   Do not alter unrelated theme rendering to make RoundedRaff work.

Use the target's existing polymorphic theme dispatch or a small
compatible extension to it.

### 4.3 Avoid architecture regressions

Do not:

-   overwrite newer `HomeActivity.cpp/.h` with the X4newH versions;
-   overwrite newer `BaseTheme` or `UITheme` files wholesale;
-   introduce a new theme engine, runtime JSON theme system, or theme
    downloader;
-   duplicate business/state logic inside `RoundedRaffTheme`;
-   create a second input/navigation framework;
-   reintroduce features already supplied by mainline under a different
    implementation;
-   carry old Lyra edits unless the audit proves they are required and
    still valid.

------------------------------------------------------------------------

## 5. Functional scope to migrate

The following is the intended X4 behavior set. During the audit, confirm
which pieces are present in X4newH, which remain valid, and which
mainline already supplies.

### 5.1 RoundedRaff Home layout

Target display: **480 × 800 portrait**.

Accepted V6/V8.4 vertical geometry:

  Region                          Y range   Height
  ---------------------------- ---------- --------
  Calendar                        10--310      300
  Reading / information card     320--680      360
  Bottom menu                    690--760       70
  Button hints                   760--800       40

Geometry arithmetic:

`10 + 300 + 10 + 360 + 10 + 70 + 40 = 800`

Do not change these proportions during unrelated migration work. Any
necessary adaptation to mainline metrics must preserve the visible
layout unless simulator evidence demonstrates a real constraint.

### 5.2 Calendar visual

Required hierarchy:

``` text
THÁNG 9

       4

THỨ SÁU
Âm lịch: 23 tháng 7
```

-   Month heading: clear, bold, medium/large.
-   Solar day: dominant, very large, centered, upright.
-   Weekday: bold.
-   Lunar date: smaller supporting line.
-   Calendar stays within the top region and must not overlap the
    reading card.

The sample values above are test data, not a production date source.

#### Digit asset and rendering

X4newH contains two candidate headers:

-   `src/components/themes/roundedraff/calendarDigits.h`
-   `src/components/themes/roundedraff/calendarDigits_RoundedRaff_Inter95_Logical.h`

Do not assume either one is correct. Inspect actual bitmap dimensions,
bit order, polarity, orientation, include sites, and renderer
expectations.

A prior simulator issue showed a sideways/inverted-looking digit with
white-on-black appearance. The accepted visual direction is a **large
upright black digit on a white background**. If the existing asset does
not meet this, correct or replace only the relevant asset/rendering path
and validate it in the simulator.

Previously documented logical bitmap properties for the Inter95 asset
were 90 × 110, 1-bit, MSB-first, with `1 = black` and `0 = white`;
verify against the actual file before relying on those values.

### 5.3 Reading / information card

Card region: `y=320`, `h=360`.

Exact headings:

``` text
ĐANG ĐỌC                         THÔNG TIN
```

Two-column layout. The information column must be titled **THÔNG TIN**,
not "THÔNG TIN SÁCH".

Support three states:

1.  No recent book.
2.  Recent book with cover.
3.  Recent book without cover.

Rules:

-   Do not draw a fake giant cover when no book is available.
-   The cover/body must begin below the headings; it must never cover
    `ĐANG ĐỌC`.
-   With a book: show title, author, reading progress, percentage,
    progress bar, and page count when the target APIs expose those
    values.
-   Without a cover: use a restrained no-cover treatment.
-   Long title: bold, maximum six lines, constrained to the information
    column. Use the target renderer's text
    measurement/wrapping/truncation functions.
-   Author follows title with a small gap.
-   Progress is lower in the information column to allow the six-line
    title.
-   Apply **measure → constrain → draw**.
-   Owner details are subordinate, compact, and regular-weight (not
    bold).

Owner sample data from the V8.4 visual:

``` text
CHỦ MÁY
Bs Phương
0843191075
nhakhoaphuong@gmail.com
```

Keep these as RoundedRaff-specific display data/configuration, not
global HomeActivity constants. Do not expose them in other themes.

### 5.4 Horizontal Home menu

Intended semantic action order:

1.  Đọc tiếp
2.  Duyệt file
3.  Sách gần đây
4.  OPDS --- only when configured/available
5.  Truyền file
6.  Cài đặt

The actual count is dynamic. No empty OPDS slot.

Visual requirements:

-   One horizontal row.
-   Icon-only buttons.
-   White background.
-   Normal border: 1 px.
-   Selected border: 3 px.
-   Selected background remains white.
-   Icon remains black and visible.
-   No black-filled selected tile.
-   Preserve the accepted compact menu proportions and button-hint
    region.

Use the target mainline's current semantic action/menu model. Do not
assume a fixed numeric menu index maps to the same action after upstream
changes. Verify plugin/OPDS selection and availability logic before
adapting the old menu.

### 5.5 Navigation and input

Intended selector behavior:

-   UP / LEFT = previous.
-   DOWN / RIGHT = next.
-   Circular wrap.
-   Confirm = activate.
-   Touch hit regions correspond to the actual drawn menu cells.
-   Hardware and touch input update the same selection state.

Reuse current mainline input/navigation infrastructure. X4newH's
`MappedInputManager` changes must be compared line-by-line with mainline
before porting.

Do not copy `PowerButtonClickDetector.h` blindly. Mainline may already
have a newer power-input pipeline.

### 5.6 Back behavior

From Home:

``` text
Back → open the most recently read book directly
```

Preserve only if this behavior is confirmed as part of the accepted
X4newH implementation and not already present in mainline. Adapt it to
the target's current recent-book APIs.

### 5.7 Calendar data service

X4newH contains:

-   `src/services/calendar/CalendarData.h`
-   `src/services/calendar/CalendarService.h`
-   `src/services/calendar/CalendarService.cpp`

The documented intended production flow:

``` text
daily generator
      ↓
small today.json
      ↓
HTTPS fetch
      ↓
validate payload
      ↓
SD cache
      ↓
CalendarData
      ↓
RoundedRaff Home renderer
```

Known source URL in X4newH:

`https://raw.githubusercontent.com/Zenkjt/x4-calendar-tool/main/today.json`

Known timezone:

`Asia/Ho_Chi_Minh`

Documented service behavior includes loading a cached value, safe
defaults, fetching via HTTPS, validating JSON, and retaining a
last-valid cache/fallback. Verify all of this in the actual source.

Migration requirements:

-   Inspect current mainline networking, TLS, storage, Wi-Fi credential,
    and JSON APIs before porting.
-   Avoid duplicate HTTP/download infrastructure.
-   Keep network and cache logic out of the theme renderer.
-   The renderer should consume a small calendar data structure.
-   Confirm startup timing, refresh behavior, failure fallback, and
    memory footprint on ESP32-C3.
-   Do not add an NTP lunar engine or large calendar database unless
    explicitly requested.

### 5.8 Power-button behavior

The previous X4 implementation included a desired double-click refresh
behavior for calendar data, while preserving normal single-click,
long-press, wake, and screenshot semantics.

Do not assume the old timing constants or detector remain appropriate.
Audit the current target's input pipeline and X4 hardware mapping first.

Required outcome, if confirmed in the audit:

-   single click: unchanged mainline behavior;
-   double click: refresh calendar data;
-   long press: unchanged mainline sleep/power behavior;
-   Power + DOWN screenshot behavior: unchanged;
-   wake-release handling: no accidental click/refresh.

Implement as a minimal adaptation inside the current input pipeline, not
as a parallel detector.

------------------------------------------------------------------------

## 6. Virtual Calendar Editor --- scope decision

The V8.4 handoff describes a **virtual/test-data editor**, not
production calendar synchronization.

The lunar-date line at its normal Home position acts as a virtual
button:

-   when selected, underline the lunar-date line;
-   Confirm opens the Calendar Editor.

Editor fields:

-   weekday;
-   solar day;
-   solar month;
-   lunar day;
-   lunar month.

Solar day selector must be a **6 × 6 grid**, not a vertical list:

``` text
01 02 03 04 05 06
07 08 09 10 11 12
13 14 15 16 17 18
19 20 21 22 23 24
25 26 27 28 29 30
31
```

Navigation:

-   LEFT/RIGHT within row;
-   UP/DOWN across rows;
-   Confirm selects;
-   selected item has a thick border.

Other selectors:

-   weekday: 7 choices;
-   solar month: 12 choices;
-   lunar day/month: values needed by the test UI.

The initial test editor may select weekday independently. Production
calendar logic may later calculate weekday automatically.

**Audit this feature before scheduling it.** Do not silently treat it as
already migrated or expand it into a production calendar editor.

------------------------------------------------------------------------

## 7. Simulator and validation

Simulator is the visual acceptance environment, not the source of truth
for architecture.

Historical environment documented in the V8.4 handoff:

-   Raspberry Pi 400;
-   Raspberry Pi OS / Debian Trixie, aarch64;
-   PlatformIO Core 6.1.19;
-   Python 3.13.x;
-   SDL2 and OpenSSL development libraries;
-   `platformio.ini` includes `platformio.local.ini`;
-   local compatibility define: `-Dmemcpy_P=memcpy`.

Historical commands (reference only; verify current local setup before
use):

``` bash
source ~/pio-venv/bin/activate
pio run -e simulator
pio run -e simulator -t run_simulator
```

The user currently works through GitHub Web, so do not make local
commands a prerequisite for every step. If simulator execution is
needed, give a clear handoff of the exact branch/commit and changed
files to the person/environment running it.

### Visual QA checklist

-   Calendar digits are upright, black on white, large, and centered.
-   Month, day, weekday, and lunar date have clear hierarchy.
-   Calendar does not collide with the reading card.
-   `ĐANG ĐỌC` and `THÔNG TIN` remain visible.
-   No-book state does not show a fake cover.
-   Cover/no-cover states both render correctly.
-   Long titles do not overflow; six-line maximum is respected.
-   Owner block is compact and regular-weight.
-   Menu count changes correctly with OPDS availability.
-   Menu hit regions match visible cells.
-   Selected state is a thick outline on white, with black icon.
-   Navigation wraps correctly.
-   Back behavior is preserved.
-   Other themes remain visually unchanged.
-   No regressions to reader, sleep, file browser, OPDS, plugins, or
    file transfer.

A source-level review is not a substitute for simulator validation.

------------------------------------------------------------------------

## 8. Recommended implementation sequence

Do not start with a broad copy operation. After the audit, migrate in
small, dependency-aware passes.

### Pass 0 --- audit and migration ledger

No source edits. Establish base/history, inventory all X4newH changes,
classify each, and identify dependencies.

**Exit condition:** user can review the migration plan before
implementation.

### Pass 1 --- Home render contract and theme isolation

-   Adapt the minimal Home rendering contract to current mainline APIs.
-   Keep mainline Home behavior as the default implementation.
-   Route custom rendering only through RoundedRaff.
-   Verify other themes retain their original Home.

**Commit boundary:** rendering contract + safe default + RoundedRaff
dispatch.

### Pass 2 --- RoundedRaff visual port

-   Port calendar, reading/information card, owner block, and horizontal
    icon menu.
-   Adapt all drawing calls to current renderer APIs.
-   Reuse accepted V8.4 geometry and typography.
-   Validate calendar bitmap orientation and polarity.

**Commit boundary:** RoundedRaff Home renderer and only the assets it
actually uses.

### Pass 3 --- Calendar data model/service

-   Port/adapt CalendarData and CalendarService only after reviewing
    mainline networking/storage.
-   Add cache, validation, fallback, and refresh behavior without
    duplicating existing infrastructure.
-   Keep test data and production data paths clearly separated.

**Commit boundary:** calendar model/service and integration.

### Pass 4 --- Home action and navigation behavior

-   Reconcile recent-books behavior with mainline.
-   Adapt menu actions and dynamic OPDS presence.
-   Restore required Back behavior.
-   Preserve touch/hardware selection synchronization.

**Commit boundary:** Home behavior only.

### Pass 5 --- X4 input/power-specific behavior

-   Adapt required mapped input behavior to current mainline.
-   Implement double-click refresh only if confirmed by source audit.
-   Preserve long press, wake, screenshot, and normal click behavior.

**Commit boundary:** input behavior only.

### Pass 6 --- Virtual Calendar Editor

Implement only after the Home/calendar data path is stable and the
feature is confirmed in the audit.

**Commit boundary:** editor activity/UI and its data integration.

### Pass 7 --- integration and regression validation

-   Build simulator.
-   Run simulator and inspect screenshots.
-   Verify all themes.
-   Check changed-file list for unrelated modifications.
-   Review the final diff.
-   Commit/push only through the user's approved workflow.

------------------------------------------------------------------------

## 9. Commit discipline and change constraints

-   One coherent feature per commit.
-   Avoid mixing UI, calendar networking, power input, and unrelated
    fixes in one commit.
-   Do not reformat entire files when only a small patch is required.
-   Do not replace newer mainline files with older X4newH files.
-   Do not delete old source files until the replacement is integrated
    and verified.
-   Keep the old branch available as a reference.
-   For each pass, report exact paths changed, behavior changed, and
    validation performed.
-   If a required behavior cannot be ported safely because the target
    API differs, stop and explain the blocker rather than guessing.

------------------------------------------------------------------------

## 10. First action for the next session

**Do the full source/history audit only. Do not edit code yet.**

Start by verifying:

1.  Current HEAD of `x4-roundedraff-mainline`.
2.  Current HEAD of `X4newH`.
3.  Current upstream `develop` HEAD.
4.  The true fork point/base and X4newH-only commits.
5.  Full changed-file list and commit history for X4newH.
6.  Target equivalents for every relevant changed file.

Then deliver the KEEP / PORT / ADAPT / DROP migration ledger and
proposed commit sequence.

The governing rule is:

> Preserve the completed X4newH behavior and design, but implement it on
> top of the newer mainline code. Migrate intent and functionality---not
> stale file snapshots.
