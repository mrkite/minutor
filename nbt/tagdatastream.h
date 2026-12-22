#ifndef TAGDATASTREAM_H
#define TAGDATASTREAM_H

#include <vector>
#include <QString>


class TagDataStream {
 public:
  TagDataStream(const char *data, unsigned long len);
  bool          empty() const     { return pos == len; }
  bool          failed() const    { return error; }
  void          fail()            { error = true; }
  unsigned long remaining() const { return pos <= len ? len - pos : 0; }
  bool          canRead(unsigned long count) const;

  quint8  r8();                                                    // read  8 bit
  quint16 r16();                                                   // read 16 bit
  quint32 r32();                                                   // read 32 bit
  quint64 r64();                                                   // read 64 bit
  void    r8_array (qint32 count, std::vector<quint8> &data_out);  // read <count> Tag_Byte_Array
  void    r32_array(qint32 count, std::vector<qint32> &data_out);  // read <count> Tag_Int_Array
  void    r64_array(qint32 count, std::vector<qint64> &data_out);  // read <count> Tag_Long_Array
  QString utf8(unsigned short count);                              // read UTF8 encoded string
  void    skip(unsigned long count);                               // skip <count> bytes of data

 private:
  inline quint8  r8_unsafe();                                      // read  8 bit (without bounds checking)
  inline quint16 r16_unsafe();                                     // read 16 bit (without bounds checking)
  inline quint32 r32_unsafe();                                     // read 32 bit (without bounds checking)
  inline quint64 r64_unsafe();                                     // read 64 bit (without bounds checking)

  const quint8  *data;
  unsigned long pos;
  unsigned long len;
  bool          error;
};

#endif // TAGDATASTREAM_H
