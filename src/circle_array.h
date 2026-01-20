#ifndef LANGDETECTPP_CIRCLE_ARRAY_H
#define LANGDETECTPP_CIRCLE_ARRAY_H

#include <array>
#include <tuple>

namespace lang_det {

  template<typename T, size_t n>
  class circle_array {
  protected:
    std::array<T, n> elements_;
    size_t count_ {0};
  public:
    static const size_t max_size = n;

    void push(T t) {
      if (count_ < n) {
        elements_[count_] = t;
        count_++;
      } else {
        for (size_t i = 1; i < n; i++) {
          elements_[i - 1] = elements_[i];
        }
        elements_[n - 1] = t;
      }
    }

    typename std::array<T, n>::iterator begin() {
      return elements_.begin();
    }

    typename std::array<T, n>::iterator end() {
      return elements_.end();
    }

    template<int N>
    std::array<T,N> getArray() {
      std::array<T,N> ret;
      for (size_t i = 0; i < N; i++)
        ret[i] = elements_[i];
      return ret;
    }

    std::tuple<T> getOne() {
      return std::make_tuple(
        elements_[0]
      );
    }

    std::tuple<T, T> getTwo() {
      return std::make_tuple(
        elements_[0],
        elements_[1]
      );
    }

    std::tuple<T, T, T> getThree() {
      return std::make_tuple(
        elements_[0],
        elements_[1],
        elements_[2]
      );
    }

  };

}

#endif