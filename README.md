[![pipeline status](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/badges/master/pipeline.svg)](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/-/commits/master)
[![coverage report](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/badges/master/coverage.svg)](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/-/commits/master)

<img src="docs/code_documentation/vendor-logo.png" alt="" width="200"/>

# Constrained Application Protocol Socket for C++
## Brief description

Asynchronous C++17 standard based CoAP Socket implementation as defined [RFC7252](https://tools.ietf.org/html/rfc7252) and the accompanying standards. Requires [std::thread](https://en.cppreference.com/w/cpp/thread/thread) library. This is not a full CoAP Server or Client implementation, but rather a core building block for either one. 

## Features

* Full communication process logging
* Configurable logging mechanism with integrated filesystem manager
* Support for custom content format types
* Support for custom encoders/decoders 
* Integrated CoAP message model
* Fully abstracted socket implementation

## Documentation

Latest stable documentation can be found [here](https://hahn-schickard.dev-hs.de/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/). 

If you want to have the latest documentation with your changes locally, you can generate it with [Doxygen](https://github.com/doxygen/doxygen) from sources by running the following: 

```bash
doxygen utility/Doxyfile 
```

This will generate an html like documentation at `[PROJECT_ROOT]/docs/code_documentation/html`. To use it open the `[PROJECT_ROOT]/docs/code_documentation/html/index.html` file with your browser. 

## Required libraries
* [std::thread](https://en.cppreference.com/w/cpp/thread/thread)

## Required dependencies
* [Python 3.7](https://www.python.org/downloads/release/python-370/)
* [conan](https://docs.conan.io/en/latest/installation.html)
