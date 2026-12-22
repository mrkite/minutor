/** Copyright (c) 2013, Sean Kasun */

#include "nbt/tagdatastream.h"


TagDataStream::TagDataStream(const char *data, unsigned long len)
  : data((const quint8 *)data)
  , pos(0)
  , len(len)
  , error(data == nullptr)
{}

bool TagDataStream::canRead(unsigned long count) const {
  return (!error) &&              // previos errors occured
         (pos <= len) &&          // prevent invalid pos (beyond len)
         (count <= (len - pos));  // safety check to prevent reading beyond the end
}

inline quint8 TagDataStream::r8_unsafe() {
  return data[pos++];
}

quint8 TagDataStream::r8() {
  if (!canRead(1)) {
    error = true;
    return 0;
  }
  return r8_unsafe();
}

inline quint16 TagDataStream::r16_unsafe() {
  quint16 r  = (quint16)data[pos++] << 8;
          r |= (quint16)data[pos++];
  return r;
}

quint16 TagDataStream::r16() {
  if (!canRead(2)) {
    error = true;
    return 0;
  }
  return r16_unsafe();
}

inline quint32 TagDataStream::r32_unsafe() {
  quint32 r  = (quint32)data[pos++] << 24;
          r |= (quint32)data[pos++] << 16;
          r |= (quint32)data[pos++] <<  8;
          r |= (quint32)data[pos++];
  return r;
}

quint32 TagDataStream::r32() {
  if (!canRead(4)) {
    error = true;
    return 0;
  }
  return r32_unsafe();
}

inline quint64 TagDataStream::r64_unsafe() {
  quint64 r  = (quint64)data[pos++] << 56;
          r |= (quint64)data[pos++] << 48;
          r |= (quint64)data[pos++] << 40;
          r |= (quint64)data[pos++] << 32;
          r |= (quint64)data[pos++] << 24;
          r |= (quint64)data[pos++] << 16;
          r |= (quint64)data[pos++] <<  8;
          r |= (quint64)data[pos++];
  return r;
}

quint64 TagDataStream::r64() {
  if (!canRead(8)) {
    error = true;
    return 0;
  }
  return r64_unsafe();
}

void TagDataStream::r8_array(qint32 count, std::vector<quint8>& data_out) {
  if ((count < 0) || (static_cast<quint32>(count) > this->remaining() / 1)) {
    error = true;
    return;
  }
  // you need to free anything read with this
  data_out.resize(count);
  if (count == 0) return;  // safety check to skip empty reads
  memcpy(&data_out[0], data + pos, count);
  pos += count;
}

void TagDataStream::r32_array(qint32 count, std::vector<qint32>& data_out) {
  if ((count < 0) || (static_cast<quint32>(count) > this->remaining() / 4)) {
    error = true;
    return;
  }
  // you need to free anything read with this
  data_out.resize(count);
  if (count == 0) return;  // safety check to skip empty reads
  for (qint32 i = 0; i < count; i++) {
    data_out[i] = r32_unsafe();
  }
}

void TagDataStream::r64_array(qint32 count, std::vector<qint64>& data_out) {
  if ((count < 0) || (static_cast<quint32>(count) > this->remaining() / 8)) {
    error = true;
    return;
  }
  // you need to free anything read with this
  data_out.resize(count);
  if (count == 0) return;  // safety check to skip empty reads
  for (qint32 i = 0; i < count; i++) {
    data_out[i] = r64_unsafe();
  }
}

QString TagDataStream::utf8(unsigned short count) {
  if (!canRead(count)) {
    error = true;
    return QString();
  }
  unsigned long old = pos;
  pos += count;
  return QString::fromUtf8(reinterpret_cast<const char *>(data) + old, count);
}

void TagDataStream::skip(unsigned long count) {
  if (!canRead(count)) {
    error = true;
    return;
  }
  pos += count;
}
