# Agent instructions

## Organization-wide pull request reviews

When asked to review pull requests across `tokensave-dev`, enumerate open
pull requests in every repository in the organization and apply any filters
the requester specified. Submit reviews through GitHub's built-in pull
request review feature.

Submit each GitHub pull request review using an authorized session for the
requester's GitHub account. Before submission, verify that GitHub reports the
requester's login for the credentials that will submit the review. With GitHub
CLI, check `gh api user --jq .login` using the same credentials and host.
For example, a review requested by `atontini` must appear on GitHub as a
review from `atontini`.

If the requester's login is unknown or an authorized session for that account
is unavailable, provide the review findings privately to the requester and
leave the GitHub review unsubmitted. Never submit the review under a bot,
GitHub App, or another person's account as a fallback.

## Organization-wide GitHub issue label colors

When creating, applying or maintaining issue labels in any `tokensave-dev`
repository, use the same label names and colors throughout the organization.

| Canonical label | Color (hex) | Meaning |
| --- | --- | --- |
| `P0-critical` | `#8B0000` | Critical, release-blocking or urgent |
| `P1-high` | `#B60205` | High priority |
| `P2-medium` | `#FBCA04` | Medium priority |
| `P3-low` | `#0E8A16` | Low priority |
| `pending-verification` | `#BFD4F2` | Awaiting reporter feedback or reproduction |

- Apply one canonical priority label to each open issue based on evidence,
  impact and urgency. Keep type and topic labels (such as `bug`,
  `enhancement`, `performance`, `database` and `testing`) separate.
- Check existing label names and hex colors before applying or creating them.
  If a shared label is missing, create it with its standardized color instead
  of allowing GitHub to create a gray label implicitly. If its color differs,
  correct the existing label in place; preserve descriptions and assignments.
- Treat `P0` and `priority: medium` as legacy names: if present, use the matching
  P0 and P2 colors respectively. Prefer the canonical names for new work.
- For other shared labels, match the existing `tokensave-cli` label of the
  same name. Preserve repository-specific labels, existing issue status and
  unrelated metadata. Never delete or rename labels solely to change a color.
- If the integration cannot edit label definitions, report the discrepancy
  and request an authorized GitHub CLI/API or UI action rather than marking it
  as fixed.
