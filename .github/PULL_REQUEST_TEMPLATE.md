## What this changes

<!-- One or two sentences. Say what and why. -->

## Checklist

- [ ] I read `CONTRIBUTING.md` and `AGENTS.md` (if an agent helped me).
- [ ] This change is one focused topic and does not include unrelated edits.
- [ ] Documentation is updated if behaviour, tools or workflows changed.
- [ ] New or changed historical / theological claims cite a source in `docs/HISTORICAL_SOURCES.md`.
- [ ] New dialogue keeps source classes and citations in the data; on-screen text has no source tags, citation keys or stage directions.
- [ ] No ROM, BIOS, save file or other copyrighted game file is included.
- [ ] I did not claim a build or test result that I did not actually see.
- [ ] Checks I ran locally (list commands and results):
  - [ ] `bash scripts/validate-repo.sh`
  - [ ] `python3 -m unittest discover -s tools/tests -v`
  - [ ] ROM build (only if you had the build tools installed)
