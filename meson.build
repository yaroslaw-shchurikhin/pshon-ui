project('pshon-ui', 'cpp', version : '1.0.0', meson_version : '>=1.3', default_options : ['cpp_std=c++20', 'warning_level=3'])
imgui_options = []
if not meson.is_subproject()
  imgui_options += ['default_library=static']
  foreach feature : ['dx9', 'dx10', 'dx11', 'dx12', 'metal', 'opengl', 'sdl2_renderer', 'sdl3_renderer', 'sdl3_gpu',
                     'vulkan', 'webgpu', 'glfw', 'sdl2', 'sdl3', 'osx', 'win', 'allegro5', 'freetype']
    imgui_options += [feature + '=disabled']
  endforeach
endif
imgui_dep = dependency('imgui', fallback : ['imgui', 'imgui_dep'], default_options : imgui_options)
inc = include_directories('include')
lib = static_library('pshon_ui', 'src/ui.cpp', include_directories : inc, dependencies : imgui_dep)
pshon_ui_dep = declare_dependency(link_with : lib, include_directories : inc, dependencies : imgui_dep)
meson.override_dependency('pshon-ui', pshon_ui_dep)
if not get_option('tests').disable_auto_if(meson.is_subproject()).disabled()
  dt = dependency('doctest', fallback : ['doctest', 'doctest_dep'])
  test('ui', executable('ui_tests', 'tests/ui.cpp', 'examples/gallery.cpp', dependencies : [dt, pshon_ui_dep]))
endif
