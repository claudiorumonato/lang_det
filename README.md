## lang_det

Fork of https://github.com/scivey/langdetectpp with no dependencies but utf8.h (included).

C++ port of the Java [language-detection](https://github.com/shuyo/language-detection) library.

It analyzes UTF8-encoded text and returns the most likely human language of the contents.

It uses the same language profiles as the original library, which are based on 1-3 character N-grams.  These profiles cover 55 different languages.

Language profiles are loaded from pre-built data files. Each data file can contain one ore more languages.

```c++
#include <string>
#include <iostream>
#include <langdetectpp.h>

int main() {
    const auto detector = detector::load("n-grams.txt");

    {
        const auto lang = detector->detect("Some english text to analyze.");
        cout << "(" << lang << ") " << detector->language_name(lang) << std::endl;
    }
    {
        const auto lang = detector->detect("Ora del testo in italiano.");
        cout << "(" << lang << ") " << detector->language_name(lang) << std::endl;
    }
}
```

```bash
(en) English
(it) Italian
```

### building

```bash
mkdir build
cd build
cmake ../
make
```

### usage
The main public-facing part of this library is the `detector` class.  This class is instantiated through the `Detector::load()` static method, which returns a `shared_ptr`.
Initializing a `detector` is relatively expensive because it needs to build up the initial ngram vs language score matrix.  Because of this, a `Detector` instance should be kept around and reused.

`detector` is thread-safe and has no mutable state.  You should only need a single instance for anything.

The most likely language for a given string is returned as a `std::string`.

There is also a utility method for getting the English name of the language code:

```c++
std::string detector::language_name(const std::string& code);
```

### license

Apache License version 2.0 (commercial-friendly) -- see the `LICENSE` file for the formal version.

Language profiles are taken from [the original Java language-detection project](https://github.com/shuyo/language-detection/blob/wiki/ProjectHome.md).  These profiles are (c) 2010-2014 Cybozu Labs, Inc., and are likewise licensed under Apache 2.0 (and are also commercial-friendly).  The `LICENSE` file contains the text of the original license for the profiles.
