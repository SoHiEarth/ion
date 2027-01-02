#include "ion/video.h"

#include <libavcodec/avcodec.h>
#include <libavcodec/packet.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libavutil/error.h>
#include <libswscale/swscale.h>

std::shared_ptr<Video> Video::Create(const std::filesystem::path& path) {
  auto video = std::shared_ptr<Video>(new Video(path));
  if (avformat_open_input(&video->format_, path.string().c_str(), nullptr,
                          nullptr) < 0)
    throw std::runtime_error("Failed to open video file.");
  if (avformat_find_stream_info(video->format_, nullptr) < 0)
    throw std::runtime_error("Failed to find stream info.");
  const AVCodec* decoder = nullptr;
  video->stream_index_ = av_find_best_stream(video->format_, AVMEDIA_TYPE_VIDEO,
                                             -1, -1, &decoder, 0);
  if (video->stream_index_ < 0)
    throw std::runtime_error("Failed to find best stream.");
  video->codec_ = avcodec_alloc_context3(decoder);
  if (!video->codec_) throw std::runtime_error("Failed to allocate decoder.");
  if (avcodec_parameters_to_context(
          video->codec_,
          video->format_->streams[video->stream_index_]->codecpar) < 0)
    throw std::runtime_error("Failed to get parameters to context.");
  if (avcodec_open2(video->codec_, decoder, nullptr) < 0)
    throw std::runtime_error("Failed to open video.");
  video->frame_ = av_frame_alloc();
  video->packet_ = av_packet_alloc();
  if (!video->frame_ || !video->packet_)
    throw std::runtime_error("Failed to allocate frame resources.");
  video->size_.x = video->codec_->width;
  video->size_.y = video->codec_->height;
  video->sws_ =
      sws_getContext(video->size_.x, video->size_.y, video->codec_->pix_fmt,
                     video->size_.x, video->size_.y, AV_PIX_FMT_RGB24,
                     SWS_BILINEAR, nullptr, nullptr, nullptr);
  if (!video->sws_) throw std::runtime_error("Failed to get sws context.");
  video->pixels_.resize(video->size_.x * video->size_.y * 3);
  return video;
}

bool Video::NextFrame(double& timestamp) {
  while (true) {
    int ret = avcodec_receive_frame(codec_, frame_);
    if (ret == 0) {
      uint8_t* dst[] = {pixels_.data()};
      int dst_stride[] = {size_.x * 3};
      sws_scale(sws_, frame_->data, frame_->linesize, 0, size_.y, dst,
                dst_stride);
      int64_t pts = frame_->best_effort_timestamp;
      if (pts == AV_NOPTS_VALUE)
        timestamp = 0.0;
      else
        timestamp = pts * av_q2d(format_->streams[stream_index_]->time_base);
      av_frame_unref(frame_);
      return true;
    }
    if (ret == AVERROR_EOF) return false;
    if (ret != AVERROR(EAGAIN)) return false;
    if (demux_eof_) {
      if (flush_sent_) return false;
      avcodec_send_packet(codec_, nullptr);
      flush_sent_ = true;
      continue;
    }
    bool sent_packet = false;
    while (!sent_packet) {
      ret = av_read_frame(format_, packet_);
      if (ret < 0) {
        demux_eof_ = true;
        break;
      }
      if (packet_->stream_index == stream_index_) {
        ret = avcodec_send_packet(codec_, packet_);
        av_packet_unref(packet_);
        if (ret < 0 && ret != AVERROR(EAGAIN)) return false;
        sent_packet = (ret >= 0);
      } else {
        av_packet_unref(packet_);
      }
    }
  }
}

void Video::Close() {
  if (sws_) sws_freeContext(sws_);
  if (packet_) av_packet_free(&packet_);
  if (frame_) av_frame_free(&frame_);
  if (codec_) avcodec_free_context(&codec_);
  if (format_) avformat_close_input(&format_);
}
