# AGENTS.md

Before making any changes in this repository, **read and follow [`REPO_RULES.md`](REPO_RULES.md)** in full.

## Non-Negotiable Summary
1. **Branch off `main` only** — never push to `main`, never self-merge, and never create deep stacked PR chains.
2. **Respect ADRs** (`docs/decisions/0001`–`0003`) — keep Kubuntu 26.04 base/APT/OS identity intact, keep native Plasma integration, preserve `fluffyos/appearance.json` atomic saves, and keep `translations/fluffyos_de.ts` complete (`lrelease -nounfinished`).
3. **Never fake QA** — never mark VM, ISO, Secure Boot, or LUKS checks as passed in `docs/test-matrix.md` or `docs/internal-candidate.md` without actually running them.
4. **Verify before pushing** — run `ctest --test-dir build --output-on-failure` (when Qt6/KF6 is available) and fast checks (`tools/check-palette.py`, `tests/image-license-inventory-test.py`, `sh tests/artwork-removal-test.sh`).
5. **Do not touch governance/CI** (`.github/`, `REPO_RULES.md`, `AGENTS.md`, `CLAUDE.md`, `CODEOWNERS`, `docs/decisions/`) unless explicitly requested by `@satixfied` or `@admiraly`.
