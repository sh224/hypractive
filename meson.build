project('hypractive', 'cpp',
  version: '0.1',
  default_options: ['buildtype=release', 'cpp_std=c++23'],
)

if meson.get_compiler('cpp').get_id() == 'gcc'
  add_project_arguments('-fno-gnu-unique', language: 'cpp')
endif

shared_module(meson.project_name(), 'main.cpp', 'dotDeco.cpp', 'DotPassElement.cpp',
  dependencies: [
    dependency('hyprland'),
    dependency('pixman-1'),
    dependency('libdrm'),
    dependency('pangocairo'),
    dependency('libinput'),
    dependency('libudev'),
    dependency('wayland-server'),
    dependency('xkbcommon'),
  ],
  install: true,
)
