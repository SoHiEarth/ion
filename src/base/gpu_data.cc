#include "ion/gpu_data.h"

#include <memory>
#include <pugixml.hpp>
#include <stdexcept>

#include "ion/assets.h"
#include "ion/render.h"

namespace {
DataDescriptor LoadDataManifest(const std::filesystem::path& path) {
  if (!std::filesystem::exists(path)) {
    throw std::runtime_error(
        std::format("GPU Data manifest does not exist at {}", path.string()));
  }
  DataDescriptor descriptor{};
  pugi::xml_document doc{};
  doc.load_file(path.c_str());
  auto root = doc.child("GPUData");
  for (auto pointer_node : root.children("AttributePointer")) {
    AttributePointer pointer{};
    pointer.size = pointer_node.attribute("size").as_int();
    pointer.type =
        static_cast<DataType>(pointer_node.attribute("type").as_int());
    pointer.normalized = pointer_node.attribute("normalized").as_bool();
    pointer.stride =
        static_cast<size_t>(pointer_node.attribute("stride").as_ullong());
    pointer.pointer = reinterpret_cast<const void*>(
        pointer_node.attribute("pointer").as_ullong());
    descriptor.pointers.push_back(pointer);
  }
  descriptor.element_enabled = root.attribute("element_enabled").as_bool();
  for (auto vertex_node : root.child("vertices").children("vertex")) {
    descriptor.vertices.push_back(vertex_node.attribute("val").as_float());
  }
  for (auto index_node : root.child("indices").children("index")) {
    descriptor.indices.push_back(index_node.attribute("val").as_uint());
  }
  return descriptor;
}
}  // namespace

GPUData::GPUData(const std::filesystem::path& path) {
  auto it = ion::gpu_datas.find(path.string());
  if (it != ion::gpu_datas.end()) {
    descriptor_ = it->second->GetDescriptor();
    id_ = it->second->GetID();
    vertex_attrib = it->second->vertex_attrib;
    vertex_buffer = it->second->vertex_buffer;
    element_enabled = it->second->element_enabled;
    element_buffer = it->second->element_buffer;
    return;
  }
  descriptor_ = LoadDataManifest(path);
  id_ = path.string();
  ion::render::ConfigureData(std::shared_ptr<GPUData>(this));
  ion::gpu_datas.insert({path.string(), std::shared_ptr<GPUData>(this)});
}
