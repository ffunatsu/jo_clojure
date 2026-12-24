#pragma once

#ifdef _WIN32
#define LIB_EXPORT __declspec(dllexport)
#else
#define LIB_EXPORT
#endif

#include "jo_clojure.h"

extern "C" {
}