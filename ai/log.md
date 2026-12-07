2026-04-24T19:25:54Z Initialized Meadowlark ai/ docs and updated AGENTS.md with wrapper direction, repo boundary rules, and near-term workflow goals.
2026-04-24T19:57:26Z Refined Meadowlark docs to reflect the longer-term architecture: Meadowlark as a specific Cottontail-based system with native support in ../Cottontail/meadowlark/ and this repo as the Python-facing side.
2026-05-10T20:05:00Z Installed Python build dependencies in the meadow conda environment and rebuilt the local pybind11 extension against ../Cottontail/bazel-bin/src/libcottontail.so; import and ldd smoke checks passed.
2026-05-10T20:12:00Z Documented the known-good local Meadowlark build and smoke-test workflow in README.md and ai/notes.md.
2026-05-10T20:17:00Z Added a simple local Makefile for dependency install, sibling Cottontail build, Meadowlark extension rebuild, and smoke checks; updated README.md and ai/notes.md to point at the make targets.
2026-05-10T20:21:00Z Made the Makefile's default target rebuild the Meadowlark pybind11 extension and updated README.md and ai/notes.md accordingly.
2026-05-10T20:25:00Z Prepared shutdown notes: confirmed README.md, Makefile, and ai/notes.md document the local build/rebuild workflow and the future-agent shutdown convention.
2026-12-02T23:21:45Z Bound Python Meadow to the native Meadow and kept one Warren snapshot per browse.py query. Rebuilt the Python 3.9 extension with the Bazel monitor dependencies and verified the browser imports it.
2026-12-03T17:53:37Z Exposed the native stop stem bm25 pipeline as Meadow.bm25 with optional b, k1, and statistics tag. Built and imported the binding in the meadow environment.
2026-12-03T17:58:21Z Moved the GCL browser and phrase query into examples/ and added a BM25 query example using the default TF-IDF metadata.
2026-12-03T20:19:37Z Updated the repository README with a Python snapshot example and documented the three command-line scripts in examples/README.md.
2026-12-03T20:23:15Z Documented how to build from sibling checkouts and create a three-row sample meadow for the Python examples.
2026-12-07T03:19:35Z Bound Meadow.ssr with optional depth and container, and added examples/ssr.py. Built the CPython 3.9 extension and syntax-checked the example.
2026-12-07T03:26:12Z Updated the SSR example to show up to 64 tokens around each cover within its container.
2026-12-07T03:35:55Z Added Meadow.manage(directory) to set up monitoring and return an open Meadow. Rebuilt the CPython 3.9 extension.
2026-12-07T07:12:04Z Exposed native local and server-side foraging as Meadow.forage, documented file selection and stored parameters, and verified the CPython 3.9 extension builds and imports.
