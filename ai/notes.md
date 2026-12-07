# Meadowlark Notes

- Repo role: Python wrapper for the sibling `../Cottontail` repository.
- More precisely:
  this repo is the Python-facing repo for the Meadowlark system, while
  Meadowlark-specific native code also lives in `../Cottontail/meadowlark/`.
- Architectural layering:
  `Cottontail` is the shared engine;
  `Cottontail/meadowlark/` holds Meadowlark-native support and regression
  coverage;
  this repo holds Python bindings, packaging, and Python workflow.
- Current package layout is minimal:
  `meadowlark/bindings.cpp` contains the pybind11 module and
  `meadowlark/__init__.py` re-exports it.
- Current exposed surface is centered on:
  `Hopper`, `Meadow.open`, `start`, `end`, `hopper`, and `translate`.
  Python `Meadow` holds the native Meadow. In `examples/browse.py`, each query runs
  inside `with meadow:`, which starts and ends a snapshot on its Warren.
- `Meadow.manage(directory)` requires an explicit directory, creates its
  managed meadow, and returns an open handle. Native setup finds the server
  executable named `meadowlark` on `PATH`.
- `Meadow.bm25(query, b=None, k1=None, tag=None)` uses the native
  `stop stem bm25` pipeline. Each ranked hit exposes `p`, `q`, `container_p`,
  `container_q`, and `score`. Omitting the tag selects untagged TF-IDF statistics.
- `Meadow.forage(filenames, query, name, tag=None, parameters=None, threads=0)`
  dispatches through native Meadow for both local and server-backed meadows.
  A dict defines or checks parameters; `None` reuses a stored definition.
- `Meadow.ssr(query, depth=10, container=None)` ranks a GCL query and returns
  the same hit type. Omitting the container selects the native default (`:`).
  `examples/ssr.py` shows a 64-token window around the shortest match, bounded
  by its ranked container.
- Build system:
  `pyproject.toml` uses `scikit-build-core`;
  `CMakeLists.txt` links against the sibling `../Cottontail` checkout and its
  Bazel build output.
- Known-good local Python build environment:
  activate the `meadow` conda environment, which currently uses CPython 3.9;
  build `../Cottontail` first so
  `../Cottontail/bazel-bin/src/libcottontail.so` exists;
  install `scikit-build-core`, `pybind11`, and `cmake` in the environment;
  rebuild from this repo with `make`, whose default target is `building`.
- Local Makefile targets:
  `make deps` installs Python build tools;
  `make cottontail` runs Cottontail's debug build in `../Cottontail`;
  `make` or `make building` rebuilds the pybind11 extension in place;
  `make checking` runs import and ldd smoke checks.
- Local rebuild caveat:
  pip may fail at the final editable-install metadata step if user
  site-packages is read-only, but the extension can still have rebuilt in place
  at `meadowlark/_meadowlark.cpython-39-x86_64-linux-gnu.so`.
- Local smoke checks:
  `python -c "import meadowlark as lark; print(lark.maxfinity)"` and
  `ldd meadowlark/_meadowlark*.so`.
- In `examples/`, `browse.py` is the interactive GCL shell, `tobe.py` runs a
  phrase query, and `bm25.py` ranks a command-line query using the default TF-IDF annotations.
- Relevant Cottontail layer for next wrapper work:
  `../Cottontail/meadowlark/` and `../Cottontail/apps/meadowlark.cc`.
- Cross-repo work is expected over time because Meadowlark is a specific
  Cottontail-based system, not just a generic binding exercise.
- Near-term wrapper target:
  collection creation/opening, TSV/JSONL ingestion, forage support, and
  ranking support from Python.
- Longer-term packaging target:
  make `import meadowlark as lark` easy for remote users, likely by shipping a
  Linux wheel that carries the native Cottontail functionality Meadowlark
  needs.
- Working delivery loop:
  improve local build/test, wrap new functionality, package/publish, repeat.
- Packaging for PyPI is intentionally deferred until the local workflow is in
  better shape.
- User shutdown phrase:
  when the user says "Get ready to shut down", prepare notes for future work,
  including concise updates to `ai/notes.md` and `ai/log.md` as appropriate,
  and suggest a commit message, but do not run any git commands.
