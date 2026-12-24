# Security Policy

## Supported versions

Reformon is in early development. There is no released version yet. Security
fixes are applied to the `main` and `develop` branches.

## Reporting a vulnerability

Please do not open a public issue for a security problem.

Report it privately to the maintainer, Steven Farless, through GitHub. If you
cannot send a private message, open a short public issue that asks for a
private channel and gives no exploit details, and wait for a reply.

Include:

- what is affected (script, workflow, patch tool or documentation);
- how to reproduce it;
- what an attacker could do;
- any suggested fix.

You should get an answer within about seven days. Please give the maintainer
a reasonable time to fix the issue before publishing details.

## What counts as a security issue

- A workflow that could expose the private base ROM, a token or a built ROM
  in logs, artifacts, caches or a public repository.
- A way for an untrusted pull request to run on a runner that holds the base
  ROM or deployment secrets.
- A flaw in `tools/patches/` or `tools/make_patch.py` that could cause a patch
  to be applied to the wrong data, overflow a buffer, or crash.
- A secret or ROM accidentally committed to this repository or stored in a
  public place.
- Command injection in `scripts/*.sh` or `scripts/publish-release.py`.

## Handling of ROMs and secrets

These rules are part of the security model:

- **No ROM is ever stored in this public repository.** The base ROM is kept in
  a separate private assets repository. `scripts/fetch-base-rom.sh` downloads
  it with a fine-grained, read-only token that is stored as the secret
  `REFORMON_ASSETS_TOKEN`.
- **Pull requests from forks do not receive secrets.** The jobs that need the
  base ROM (`develop-patch` in `build.yml` and `release` in `release.yml`) run
  only on pushes to `develop` and on tags, never on `pull_request`.
- **No ROM is uploaded.** The compile job uploads only a JSON report with
  hashes and sizes. The patch jobs upload patches and metadata only. The
  temporary base ROM and built ROM are deleted at the end of the job, and
  GitHub-hosted runners are discarded after each job.
- **The token never appears in logs.** It is passed to `curl` through a
  configuration on standard input, not on the command line.
- **A leaked ROM cannot be revoked.** If a ROM is accidentally committed or
  uploaded, delete the file, purge it from git history, rotate the assets
  token, and treat it as a legal problem as well as a security problem.

### Why there is no self-hosted runner

A self-hosted runner would keep the base ROM on a private machine, which
sounds safer at first. On a **public** repository it is usually less safe:
workflow files from a pull request can request any runner label, so a
malicious pull request that a maintainer approves could try to run on the
runner that holds the ROM. GitHub's own guidance is to avoid self-hosted
runners for public repositories.

The private-assets-repository design avoids that risk. If you still prefer a
self-hosted runner, make the runner ephemeral, keep it offline except during a
release, and never run fork pull request workflows on it. Do not change
`.github/workflows/` to target a self-hosted runner without a security review.

### If you use a personal access token

Create a **fine-grained** token limited to the single private assets
repository with only "Contents: Read-only" permission. Do not use a classic
token with access to all your repositories. Set a short expiry and rotate the
token when it expires.

## Scope outside this project

The security of your emulator, your operating system, GitHub itself and the
upstream pret projects is outside the scope of this policy. Report those
issues to their maintainers.
