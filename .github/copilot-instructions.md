# Copilot Instructions for FluffyOS

Always read and follow `REPO_RULES.md` before proposing or making changes.

- Work on a dedicated branch off `main`; keep PRs small, flat, and linked to an issue.
- Preserve Kubuntu 26.04 LTS base integrity (`docs/decisions/0001`–`0003`), WCAG contrast checks, and German translations (`translations/fluffyos_de.ts`).
- Never fabricate VM/ISO qualification logs in `docs/test-matrix.md` or `docs/internal-candidate.md`.
- Never commit build outputs, `.deb`/`.iso` artifacts, or secrets, and never edit `.github/` or `REPO_RULES.md` unless explicitly requested.
