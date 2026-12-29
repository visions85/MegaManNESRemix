#!/bin/sh
# Lists who opened an issue or pull request and is not in THANKS.md, with each report and how it ended.
# These are candidates, not a to-do list: only confirmed bugs, ideas that went in and code we used earn a place
# (see "Rules the user set" in HANDOFF.md). Also names who is in THANKS.md but not on the game's CREDITS page.
# Prints nothing when everyone is listed. Needs `gh`, signed in.
set -eu
repo=visions85/MegaManNESRemix
top=$(dirname "$0")/../..
thanks=$top/THANKS.md
grep -oE '^- \*\*\[[^]]+\]' "$thanks" | tr -d '*[]' | cut -c3- | while read -r user; do
    tr '[:lower:]' '[:upper:]' < "$top/src/mm6_credits.inc" | sed 's/\\N/ /g; s/"/ /g' |
        grep -qwF "$(printf '%s' "$user" | tr '[:lower:]' '[:upper:]')" || echo "$user: not in src/mm6_credits.inc"
done
rows=$(gh api --paginate "repos/$repo/issues?state=all&per_page=100" --jq '.[] | select(.user.type == "User")
    | [.user.login, .number, (if .pull_request then "pull request" else "issue" end), (.state_reason // .state), .title] | @tsv')
printf '%s\n' "$rows" | sort -k1,1 -k2,2n | while IFS="$(printf '\t')" read -r user number kind state title; do
    [ -z "$user" ] || [ "$user" = visions85 ] || grep -qiF "https://github.com/$user)" "$thanks" ||
        printf '%s: %s %s (%s) %s\n' "$user" "$kind" "$number" "$state" "$title"
done
