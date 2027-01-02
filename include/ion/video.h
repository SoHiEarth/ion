#ifndef ION_BASE_VIDEO_H
#define ION_BASE_VIDEO_H

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

#include <filesystem>
#include <glm/glm.hpp>
#include <utility>
#include <vector>

struct Video {
 private:
  AVFormatContext* format_ = nullptr;
  AVCodecContext* codec_ = nullptr;
  AVFrame* frame_ = nullptr;
  AVPacket* packet_ = nullptr;
  SwsContext* sws_ = nullptr;

  int stream_index_ = -1;

  bool demux_eof_ = false;
  bool flush_sent_ = false;

  double first_pts_ = 0.0;

  std::filesystem::path path_;

  explicit Video(std::filesystem::path path) : path_(std::move(path)) {};

 public:
  glm::ivec2 size_;
  std::vector<unsigned char> pixels_;
  static std::shared_ptr<Video> Create(const std::filesystem::path& path);
  bool NextFrame(double& timestamp);
  void Close();
  ~Video() { Close(); }
};

#endif  // ION_BASE_VIDEO_H
