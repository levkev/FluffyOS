# FluffyOS Repository Rules for Agents

Mandatory rules for automated agents and contributors working in `levkev/FluffyOS`.

## 1. Read First, Stay in Scope
- Read `README.md`, `docs/decisions/` (ADRs `0001`–`0003`), and the linked issue before changing code.
- Make only changes directly required by the task. No drive-by refactors, formatting churn, or unsolicited edits to unrelated files.

## 2. Branching & Pull Requests (Flat, Small, Fast)
- **Never** push directly to `main`, force-push shared branches, or merge PRs without explicit human approval and passing CI.
- Branch directly off up-to-date `main` using a clear name (`feat/<topic>`, `fix/<issue>`, `docs/<topic>`, `chore/<topic>`).
- **Do not build deep stacked PR chains.** Keep PRs flat off `main` and small/single-purpose. Only stack 1 level if strictly blocked on an unmerged prerequisite, and note it in the PR body.
- Link every PR to an issue (e.g. `Closes #123`) and fill out `.github/pull_request_template.md` completely.

## 3. FluffyOS Architectural Invariants
- **Kubuntu 26.04 LTS base (`docs/decisions/0001-kubuntu-plasma.md`):** Do not overwrite Kubuntu OS identification, Ubuntu kernel/APT sources, or bypass native KDE Plasma Wayland integration.
- **Native Plasma & launchers (`docs/decisions/0002-native-plasma-widgets.md`):** Keep Steam/Proton, Heroic, and Bottles owning their own runtimes/environments. Keep Fluffy Navigation and Desktop Cards as native Plasma widgets.
- **Per-user appearance store (`docs/decisions/0003-per-user-appearance.md`):** Preserve `fluffyos/appearance.json` v1 compatibility, atomic saves (`QSaveFile`), revision conflict checks, and undo recovery.
- **Accessibility & contrast:** Any palette or theme change must pass `tools/check-palette.py` and `tools/check-kde-contrast.py` (WCAG contrast minimums).
- **German localization:** `CMakeLists.txt` compiles `translations/fluffyos_de.ts` with `lrelease -nounfinished`. Any new or changed user-facing string in Hub, Bridge, widgets, or wallpapers must include its German translation.

## 4. Truthful Verification (Zero Fake QA)
- Run the relevant checks before pushing:
  - Full build & tests (on Kubuntu 26.04 / Qt6+KF6): `cmake -S . -B build -G Ninja && cmake --build build && ctest --test-dir build --output-on-failure`
  - Fast checks (anywhere): `python3 tools/check-palette.py`, `python3 tests/image-license-inventory-test.py`, `sh tests/artwork-removal-test.sh`, and `bash -n` / `sh -n` on edited scripts.
  - Packaging changes: verify `debian/*.install`, `debian/control`, and `dpkg-buildpackage -b -us -uc` when in a Debian/Kubuntu environment.
- **Never fabricate test or VM qualification results.** Do not edit `docs/test-matrix.md`, `docs/internal-candidate.md`, or `docs/progress.md` to claim VM, ISO, Secure Boot, LUKS, or display checks passed unless you actually executed them and have real output. Clearly state in the PR what ran and what was not run.

## 5. Safety & Protected Files
- Never commit secrets, tokens, local config, build outputs (`build/`), packages (`*.deb`, `*.changes`, `*.buildinfo`), or disk images (`*.iso`).
- Never modify `.github/`, `REPO_RULES.md`, `AGENTS.md`, `CLAUDE.md`, `CODEOWNERS`, or `docs/decisions/` unless explicitly asked by `@satixfied` or `@admiraly`.
- Never disable tests, loosen contrast/lint thresholds, or bypass CI checks to make a PR pass.

## 6. When Blocked
- If requirements are ambiguous, a check requires a Kubuntu 26.04 VM you don't have, or an unrelated failure blocks progress, stop, report the exact command/output on the issue or PR, and ask `@satixfied` or `@admiraly` for direction.
