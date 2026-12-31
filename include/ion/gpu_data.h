#ifndef ION_BASE_GPU_DATA_H
#define ION_BASE_GPU_DATA_H

#include <cstdint>
#include <filesystem>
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
  DataDescriptor descriptor_;
  std::filesystem::path path_;
  explicit GPUData(const std::filesystem::path& path);

 public:
  unsigned int vertex_attrib = 0, vertex_buffer = 0;
  bool element_enabled = false;
  unsigned int element_buffer = 0;
  std::filesystem::path GetPath() const { return path_; }
  const DataDescriptor& GetDescriptor() const { return descriptor_; }
  static std::shared_ptr<GPUData> Create(const std::filesystem::path& path);
};

#endif  // ION_BASE_GPU_DATA_H
