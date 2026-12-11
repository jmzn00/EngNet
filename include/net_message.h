#ifndef NET_MESSAGE_H
#define NET_MESSAGE_H

#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>
#include <ostream>
#include <type_traits>
#include <vector>
namespace net {

template <typename T> struct message_header {
  T id{};
  std::uint32_t size = 0;
};

template <typename T> struct message {
  message_header<T> header{};
  std::vector<std::uint8_t> body;

  std::size_t size() const { return sizeof(message_header<T>) + body.size(); }

  friend std::ostream &operator<<(std::ostream &os, const message<T> &msg) {
    os << "ID: " << static_cast<int>(msg.header.id)
       << " Size:" << msg.header.size;
    return os;
  }

  template <typename DataType>
  friend message<T> &operator<<(message<T> &msg, const DataType &data) {
    static_assert(std::is_standard_layout<DataType>::value,
                  "Data is too complex to be pushed");

    std::size_t i = msg.body.size();
    msg.body.resize(msg.body.size() + sizeof(DataType));
    std::memcpy(msg.body.data() + i, &data, sizeof(DataType));
    msg.header.size = static_cast<std::uint32_t>(msg.body.size());

    return msg;
  }

  template <typename DataType>
  friend message<T> &operator>>(message<T> &msg, DataType &data) {
    static_assert(std::is_standard_layout<DataType>::value,
                  "Data is too complex to be pulled");

    std::size_t i = msg.body.size() - sizeof(DataType);
    std::memcpy(&data, msg.body.data() + i, sizeof(DataType));
    msg.body.resize(i);
    msg.header.size = static_cast<std::uint32_t>(msg.body.size());
    return msg;
  }
};

template <typename T> class connection;

template <typename T> struct owned_message {
  std::shared_ptr<connection<T>> remote = nullptr;
  message<T> msg;

  friend std::ostream &operator<<(std::ostream &os,
                                  const owned_message<T> &msg) {
    os << msg.msg;
    return os;
  }
};

} // namespace net
#endif
