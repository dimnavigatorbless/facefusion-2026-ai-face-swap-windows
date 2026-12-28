project('facefusion_2026', 'c', version : '3.10.1', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('m'), dependency('dl')]

executable('facefusion_2026', 'bin/main.c', 'src/playlist.c', 'src/options.c', 'src/events.c', dependencies : deps, install : true)
