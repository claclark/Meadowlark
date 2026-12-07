#include "meadowlark/meadow.h"
#include "meadowlark/server.h"
#include <iomanip>
#include <limits>
#include <locale>
#include <optional>
#include <sstream>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace {
std::shared_ptr<cottontail::meadowlark::Meadow> open_meadow(const std::string &path) {
  std::string error;
  auto warren = cottontail::Warren::make(path, &error);
  if (!warren)
    throw std::runtime_error(error);
  auto meadow = cottontail::meadowlark::Meadow::make(warren, &error);
  if (!meadow)
    throw std::runtime_error(error);
  return meadow;
}

struct HopperIter {
  cottontail::Hopper *hopper;
  cottontail::addr k = cottontail::minfinity + 1;

  HopperIter(cottontail::Hopper *h) : hopper(h) {}

  pybind11::object next() {
    cottontail::addr p, q;
    cottontail::fval v;
    hopper->tau(k, &p, &q, &v);
    if (p >= cottontail::maxfinity)
      throw pybind11::stop_iteration();
    k = p + 1;
    return pybind11::make_tuple(p, q, v);
  }
};
} // namespace

PYBIND11_MODULE(_meadowlark, m) {
  m.doc() = "Meadowlark: Python wrapper for Cottontail annotative indexing";
  m.attr("maxfinity") = pybind11::int_(cottontail::maxfinity);
  m.attr("minfinity") = pybind11::int_(cottontail::minfinity);
  m.def("fval2int", &cottontail::fval2addr, pybind11::arg("v"),
        "Decode an floating feature value into an integer feature value");
  pybind11::class_<HopperIter>(m, "HopperIter")
      .def("__iter__", [](HopperIter &self) -> HopperIter & { return self; })
      .def("__next__", &HopperIter::next);
  pybind11::class_<cottontail::Hopper, std::unique_ptr<cottontail::Hopper>>(
      m, "Hopper")
      .def("tau",
           [](cottontail::Hopper &self, cottontail::addr k) {
             cottontail::addr p, q;
             cottontail::fval v;
             self.tau(k, &p, &q, &v);
             return pybind11::make_tuple(p, q, v);
           })
      .def("rho",
           [](cottontail::Hopper &self, cottontail::addr k) {
             cottontail::addr p, q;
             cottontail::fval v;
             self.rho(k, &p, &q, &v);
             return pybind11::make_tuple(p, q, v);
           })
      .def("uat",
           [](cottontail::Hopper &self, cottontail::addr k) {
             cottontail::addr p, q;
             cottontail::fval v;
             self.uat(k, &p, &q, &v);
             return pybind11::make_tuple(p, q, v);
           })
      .def("ohr",
           [](cottontail::Hopper &self, cottontail::addr k) {
             cottontail::addr p, q;
             cottontail::fval v;
             self.ohr(k, &p, &q, &v);
             return pybind11::make_tuple(p, q, v);
           })
      .def(
          "__iter__",
          [](cottontail::Hopper &self) { return HopperIter(&self); },
          pybind11::keep_alive<0, 1>());
  using cottontail::meadowlark::Meadow;
  using cottontail::RankingResult;
  pybind11::class_<RankingResult>(m, "RankingResult")
      .def_property_readonly("p", &RankingResult::p)
      .def_property_readonly("q", &RankingResult::q)
      .def_property_readonly("container_p", &RankingResult::container_p)
      .def_property_readonly("container_q", &RankingResult::container_q)
      .def_property_readonly("score", &RankingResult::score);
  pybind11::class_<Meadow, std::shared_ptr<Meadow>>(m, "Meadow")
      .def_static("open", &open_meadow, pybind11::arg("path") = ".")
      .def_static("manage",
                  [](const std::string &directory) {
                    std::string error;
                    if (!cottontail::meadowlark::manage(directory, "", &error))
                      throw std::runtime_error(error);
                    return open_meadow(directory);
                  },
                  pybind11::arg("directory"),
                  "Create a managed workspace, start monitoring it, and return its Meadow.")
      .def("start", [](Meadow &self) { self.warren()->start(); })
      .def("end", [](Meadow &self) { self.warren()->end(); })
      .def(
          "forage",
          [](Meadow &self, const std::vector<std::string> &filenames,
             const std::string &query, const std::string &name,
             const std::optional<std::string> &tag,
             const std::optional<std::map<std::string, std::string>> &parameters,
             size_t threads) {
            std::string error;
            const auto native_tag = tag.value_or("");
            bool ok = parameters
                          ? self.forage(filenames, query, name, native_tag,
                                        *parameters, &error, threads)
                          : self.forage(filenames, query, name, native_tag,
                                        &error, threads);
            if (!ok)
              throw std::runtime_error(error);
          },
          pybind11::arg("filenames"), pybind11::arg("query"),
          pybind11::arg("name"), pybind11::arg("tag") = pybind11::none(),
          pybind11::arg("parameters") = pybind11::none(),
          pybind11::arg("threads") = 0,
          "Annotate query matches in selected files. An empty list selects all "
          "eligible files. Supply a parameter dict to define or check the "
          "forager; omit it to reuse its stored definition.")
      .def(
          "bm25",
          [](Meadow &self, const std::string &query, std::optional<double> b,
             std::optional<double> k1, const std::optional<std::string> &tag) {
            std::ostringstream pipeline;
            pipeline.imbue(std::locale::classic());
            pipeline << std::setprecision(std::numeric_limits<double>::max_digits10);
            if (b)
              pipeline << "bm25:b=" << *b << ' ';
            if (k1)
              pipeline << "bm25:k1=" << *k1 << ' ';
            pipeline << "stop stem bm25";
            std::string error;
            auto hits = self.rank(query, tag.value_or(""), pipeline.str(), &error);
            if (!error.empty())
              throw std::runtime_error(error);
            return hits;
          },
          pybind11::arg("query"), pybind11::arg("b") = pybind11::none(),
          pybind11::arg("k1") = pybind11::none(),
          pybind11::arg("tag") = pybind11::none(),
          "Rank a query using the stop stem bm25 pipeline. Omitted parameters use the native defaults.")
      .def(
          "ssr",
          [](Meadow &self, const std::string &query, size_t depth,
             const std::optional<std::string> &container) {
            std::string error;
            auto hits = container ? self.ssr(query, *container, depth, &error)
                                  : self.ssr(query, depth, &error);
            if (!error.empty())
              throw std::runtime_error(error);
            return hits;
          },
          pybind11::arg("query"), pybind11::arg("depth") = 10,
          pybind11::arg("container") = pybind11::none(),
          "Rank containers by shortest-substring matches of a GCL query. "
          "The default container is the Meadowlark data object (:).")
      .def("__enter__",
           [](std::shared_ptr<Meadow> self) {
             self->warren()->start();
             return self;
           })
      .def("__exit__",
           [](Meadow &self, pybind11::handle, pybind11::handle,
              pybind11::handle) { self.warren()->end(); })
      .def(
          "hopper",
          [](Meadow &self, const std::string &gcl) {
            std::string error;
            std::unique_ptr<cottontail::Hopper> hopper =
                self.warren()->hopper_from_gcl(gcl, &error);
            if (!hopper)
              throw std::runtime_error(error);
            return hopper;
          })
      .def(
          "translate",
          [](Meadow &self, cottontail::addr p, cottontail::addr q) {
            return self.warren()->txt()->translate(p, q);
          },
          pybind11::arg("p"), pybind11::arg("q"));
}
