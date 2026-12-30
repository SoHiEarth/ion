#include "ion/script.h"

#include <Python.h>

#include <filesystem>

#include "ion/log.h"

namespace ion::script::internal {
bool python_initialized = false;
}

namespace {
bool CheckPythonExists() {
  // If the "Lib" directory doesn't exist, Python is not properly set up
  // To fix this, set the PYTHONHOME environment variable to point to your
  // Python installation, or copy the "Lib" directory from your Python
  // installation to the directory the working directory.
  return std::filesystem::exists("Lib");
}
}  // namespace

void ion::script::internal::RunScript(
    std::string_view script, std::string_view func,
    const std::map<std::string, std::string>& parameters) {
  if (!python_initialized) {
    return;
  }
  auto* p_name = PyUnicode_DecodeFSDefault(script.data());
  auto* p_module = PyImport_Import(p_name);
  Py_DECREF(p_name);
  if (!p_module) {
    PyErr_Print();
    return;
  }
  auto* p_func = PyObject_GetAttrString(p_module, func.data());
  if (p_func && PyCallable_Check(p_func)) {
    PyObject* p_dict = PyDict_New();
    for (const auto& [key, value] : parameters) {
      PyObject* p_value = PyUnicode_FromString(value.c_str());
      PyDict_SetItemString(p_dict, key.c_str(), p_value);
      Py_DECREF(p_value);
    }
    PyObject* p_args = PyTuple_Pack(1, p_dict);
    Py_DECREF(p_dict);
    PyObject* p_value = PyObject_CallObject(p_func, p_args);
    Py_DECREF(p_args);
    if (p_value != nullptr) {
      Py_DECREF(p_value);
    } else {
      PyErr_Print();
    }
  } else {
    if (PyErr_Occurred()) PyErr_Print();
  }
  Py_XDECREF(p_func);
  Py_DECREF(p_module);
}

void ion::script::Init() {
  internal::python_initialized = CheckPythonExists();
  if (!internal::python_initialized) {
    ion::log::Warn("Python library not found, skipping initialization.");
    return;
  }
  Py_Initialize();
}

void ion::script::Quit() {
  if (!internal::python_initialized) {
    return;
  }
  Py_Finalize();
}

void ion::script::Update(const std::shared_ptr<World>& world) {
  if (!internal::python_initialized) {
    return;
  }
  if (world->GetComponentSet<Script>().empty()) {
    return;
  }
  for (auto& [entity, script] : world->GetComponentSet<Script>()) {
    internal::RunScript(script->path, script->module_name, script->parameters);
  }
}
