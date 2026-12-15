# Go Light authored coverage

From the repository root with Node 24 and Python 3:

```sh
npm ci --ignore-scripts
npm ci --prefix .github/test-fixtures/go-coverage --ignore-scripts
npm exec -- playwright install --only-shell chromium
node .github/test-fixtures/go-coverage/report.cjs
```

The opt-in report instruments all authored TypeScript and runs the existing
rules and browser tests plus the additional cases. Browser specs are copied
to a temporary checkout and use localhost instead of their usual file URL.
No test tools are needed at runtime. Pull requests get the same report as a
non-blocking CI step; no coverage percentage is enforced. The remaining gaps
include defensive startup checks and branches a legal Go position cannot reach.
