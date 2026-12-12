## Summary
- **What changed:**
- **Why:**
- **Linked issue:** Closes #

## Authorship
- [ ] Human-authored
- [ ] AI-agent assisted / authored (reviewed by a human before opening)

## Verification (check ONLY what was actually run)
- [ ] `ctest --test-dir build --output-on-failure`
- [ ] `python3 tools/check-palette.py` / `tests/image-license-inventory-test.py` / `sh tests/artwork-removal-test.sh`
- [ ] `dpkg-buildpackage -b -us -uc` (if packaging/install paths changed)
- [ ] Disposable Kubuntu 26.04 VM check (if desktop/installer/ISO behavior changed)
- [ ] Not run on VM (explain why below)

**Verification notes / command output:**

## Guardrail Checklist
- [ ] Branched directly off `main` (not a deep stacked PR chain)
- [ ] Respects `docs/decisions/0001`–`0003`
- [ ] Updated `translations/fluffyos_de.ts` if any user-facing strings changed
- [ ] Did **not** edit `docs/test-matrix.md` or `docs/internal-candidate.md` with unverified VM claims
