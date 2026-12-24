# The pages of docs/: every page is in docs/index.json, and the website made from them has no dead link.
scfa_check_only_on_github("after a merge it writes the pages of the day and brings them into master"
  "tools/docs/build.py release" "tools/docs/build.py render" "DOCS_PUSH_KEY")
scfa_check_step(python3 tools/docs/index.py render --check)
scfa_lock(tmp/docs)
scfa_check_run(python3 tools/docs/build.py site --out "${SCFA_ROOT}/tmp/docs/site")
scfa_unlock(tmp/docs)
