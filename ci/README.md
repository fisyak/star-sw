# Incremental STAR container builds

GitHub Actions and Jenkins both call [build-star.sh](build-star.sh).
Main and PR builds use the latest available Cons snapshot for their ROOT
and compiler combination, for example
`ghcr.io/star-bnl/star-sw:cons-main-root6-gcc485`. The script pins the
snapshot by digest for the duration of the build.

Each build starts with a fresh checkout. Cons checks the signature of
each target against the mounted cache and builds any misses. There is
no repository fingerprint, revision comparison or expiration. A missing
snapshot leaves ccache available. Release branches and tags use plain
builds.

- PRs use the snapshot read-only and keep separate compiler caches.
- Main copies hits and new outputs into a fresh cache. Only targets
  requested by this build carry forward. The runtime and cache images
  are exported separately from the same BuildKit stage.

## Rebuild locally

From the repository root, use `pr` mode even when building `main`.
The `main` mode also pushes a new Cons snapshot to GHCR.

```bash
BRANCH="$(git branch --show-current)" bash ci/build-star.sh pr root6 gcc485 \
  --platform linux/amd64 --load --tag star-sw:local
```

The helper builds the current working tree. `BRANCH` selects the
local compiler cache. For a detached checkout, supply a stable name such
as `BRANCH=local-main`. CI uses a PR number or manual build ID to
keep its existing caches.

`Using Cons snapshot` identifies the input image. `Retrieved ... from cache`
shows actual reuse. Correctness depends on the inputs Cons tracks. A
missing dependency or a toolchain change invisible to Cons can result in
stale outputs. To compare against a build without native reuse, run this
from a fresh checkout.

```bash
bash ci/build-star.sh plain root6 gcc485 --load --tag star-sw:local
```

# Publish main containers on GitHub

On `main`, the [Jenkins container pipeline](../Jenkinsfile.containers)
only checks out Gitea and pushes that revision to GitHub. Configure the
Gitea webhook and branch discovery to run this job for every `main`
update with full history. Each push that advances GitHub `main` triggers
[Build Containers](../.github/workflows/build-containers.yml), which
publishes the four ROOT/compiler images, the Cons snapshots and `latest`.
Jenkins reports the sync result. Check GitHub Actions for the build result.

1. Reuse the Jenkins **Username with password** credential selected by
   `GHCR_CREDENTIALS_ID` (default `ghcr-star-sw`). Use the GitHub username
   and a classic PAT with `write:packages` for GHCR, `public_repo` (or
   `repo`) for Git pushes and `workflow` for changes under
   `.github/workflows/`. Verify that the token owner can push directly to
   `main` under the repository's branch rules.
2. The HTTPS push uses the Jenkins Git plugin's `gitUsernamePassword`
   binding. Check that the Git tool is named `Default` in Jenkins and that
   publishing agents can reach `https://github.com`.
3. Restrict this credential to trusted publishing jobs and agents. The
   same PAT is available to container builds on `SL*` branches and tags,
   so restrict who can create or update those refs.

The push updates only `main` and never forces a divergent history. After
three failed push attempts the Jenkins job fails. Fix the sync error and
rebuild the latest `main` in Jenkins. If the GitHub build failed after a
successful sync, rerun it in GitHub Actions. Pushing an unchanged commit
does not start another build.

Jenkins still publishes Gitea `SL*` branches and tags locally. The sync
leaves those refs untouched. GitHub's release and tag triggers still
apply to pushes made directly to GitHub. The separate Jenkins test
pipeline continues to build temporary images for local tests.

Run `groovy tests/ci/test_container_routing.groovy` from the repository
root to check which refs Jenkins syncs or publishes.
