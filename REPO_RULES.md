# Repository Rules for Agents

Guidelines for automated agents contributing to this GitHub repository.

## 1. Understand Before Acting
- Read `README.md`, existing docs, and relevant issues/PRs before making changes.
- Stay strictly within the scope of the assigned task; avoid unrelated refactors or formatting churn.

## 2. Branching & Commits
- Never push directly to the default branch (`main` / `master`). Always work on a dedicated branch (e.g., `feat/<topic>`, `fix/<issue>`).
- Sync with the latest default branch before opening or updating a PR.
- Keep commits small, focused, and written with clear, imperative commit messages.

## 3. Code Quality & Verification
- Follow the repository's existing conventions, architecture, and formatting.
- Run the relevant test suite, linter, and build checks before pushing; fix any failures introduced by your changes.
- Add or update tests when introducing new behavior or fixing bugs.

## 4. Pull Requests & Issues
- Keep PRs small and single-purpose, and link them to the corresponding issue (e.g., `Closes #123`).
- Provide a concise PR description covering **what changed**, **why**, and **how it was verified**.
- Do not merge PRs unless explicitly instructed and all required checks and reviews pass.

## 5. Safety & Boundaries
- Never commit secrets, tokens, credentials, local config, or build artifacts.
- Never force-push to shared branches, rewrite public history, or bypass branch protection/CI checks.
- Do not modify CI workflows, permissions, or repository settings unless explicitly requested.

## 6. When Blocked
- If requirements are ambiguous, permissions are missing, or unrelated CI failures block progress, document the exact blocker on the issue/PR and ask for human input instead of guessing.
