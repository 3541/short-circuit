load("@bazel_skylib//lib:selects.bzl", "selects")
load("@rules_cc//cc:cc_binary.bzl", "cc_binary")
load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc:cc_test.bzl", "cc_test")

_C_FLAGS = [
    "-std=c23",
    "-fvisibility=hidden",
    "-fstack-protector",
    "-Werror",
    "-Wall",
    "-Wextra",
    "-Wbad-function-cast",
    "-Wcast-align",
    "-Wconversion",
    "-Wdisabled-optimization",
    "-Wfloat-equal",
    "-Wformat-nonliteral",
    "-Wformat-security",
    "-Wimplicit",
    "-Wmissing-declarations",
    "-Wmissing-prototypes",
    "-Wnested-externs",
    "-Wnull-dereference",
    "-Wpacked",
    "-Wpointer-arith",
    "-Wshadow",
    "-Wstack-protector",
    "-Wstrict-prototypes",
    "-Wundef",
] + select({
    "@a3//bazel/compiler:clang": [],
    "@a3//bazel/compiler:gcc": [
        "-Wduplicated-branches",
        "-Wduplicated-cond",
        "-Wlogical-op",
    ],
}) + selects.with_or({
    ("@platforms//os:macos", "@platforms//os:openbsd"): [],
    "//conditions:default": ["-fstack-clash-protection"],
})

_FEATURES = select({
    "@platforms//os:macos": ["-macos_minimum_os", "-macos_default_link_flags"],
    "//conditions:default": [],
})

def _wrap(macro, *, copts = [], features = [], **kwargs):
    macro(
        copts = _C_FLAGS + copts,
        features = _FEATURES + features,
        **kwargs
    )

def sc_cc_library(**kwargs):
    _wrap(cc_library, **kwargs)

def sc_cc_binary(**kwargs):
    _wrap(cc_binary, **kwargs)

def sc_cc_test(**kwargs):
    _wrap(cc_test, **kwargs)
