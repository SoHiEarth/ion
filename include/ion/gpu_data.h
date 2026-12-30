#ifndef ION_BASE_GPU_DATA_H
#define ION_BASE_GPU_DATA_H

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

enum class DataType : std::uint8_t { kInt, kUnsignedInt, kFloat };
struct AttributePointer {
  int size = 2;
  DataType type = DataType::kFloat;
  bool normalized = false;
  size_t stride = 0;
  const void* pointer = nullptr;
};

struct DataDescriptor {
  std::vector<AttributePointer> pointers;
  bool element_enabled = false;
  std::vector<float> vertices;
  std::vector<unsigned int> indices;
};

struct GPUData {
 private:
  const DataDescriptor descriptor_;
  std::string id_;

 public:
  unsigned int vertex_attrib = 0, vertex_buffer = 0;
  bool element_enabled = false;
  unsigned int element_buffer = 0;
  const std::string& GetID() const { return id_; }
  const DataDescriptor& GetDescriptor() const { return descriptor_; }
  GPUData(DataDescriptor desc, std::string_view new_id)
      : descriptor_(std::move(desc)), id_(new_id) {}
};

#endif  // ION_BASE_GPU_DATA_H
