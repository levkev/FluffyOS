# CLAUDE.md

Read and follow [`REPO_RULES.md`](REPO_RULES.md) and [`AGENTS.md`](AGENTS.md) before making any changes.

Key rules:
- Branch flat off `main`; keep PRs small and single-purpose; never push to `main` or merge unapproved PRs.
- Follow `docs/decisions/0001`–`0003`, keep WCAG contrast passing, and update `translations/fluffyos_de.ts` for any UI text changes.
- Never fabricate VM/ISO qualification results in `docs/test-matrix.md` or `docs/internal-candidate.md`.
- Run local tests (`ctest` / `tools/check-palette.py` / `tests/image-license-inventory-test.py` / `sh tests/artwork-removal-test.sh`) and report honestly in the PR description.
- Do not modify `.github/`, `REPO_RULES.md`, `AGENTS.md`, `CLAUDE.md`, or `docs/decisions/` unless explicitly asked.
