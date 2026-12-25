project('singularity-machines', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-machines"', language: 'c')
subdir('po')

prefix = get_option('prefix')
foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gtk_dep = dependency('sit-1', version: '>= 4.12')
  gee_dep = dependency('gee-0.8')
  json_dep = dependency('json-glib-1.0')
  gio_unix_dep = dependency('gio-unix-2.0')
  m_dep = meson.get_compiler('c').find_library('m', required: false)

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  config_c_args = [
    '-DMACHINES_SYSCONFDIR="@0@"'.format(prefix / get_option('sysconfdir')),
    '-DMACHINES_DATADIR="@0@"'.format(prefix / get_option('datadir')),
    '-DMACHINES_DEFAULT_BACKEND="@0@"'.format(get_option('vm-backend')),
    '-DMACHINES_DEFAULT_QEMU="@0@"'.format(get_option('qemu')),
    '-DMACHINES_FIRMWARE_DIRS="@0@"'.format(get_option('firmware-dirs')),
    '-DMACHINES_OSINFO_DIRS="@0@"'.format(get_option('osinfo-dirs')),
  ]
  vala_args = ['--pkg=posix']
  if get_option('libvirt')
    vala_args += ['-D', 'HAVE_LIBVIRT']
  endif

  core_sources = files(
    'legacy/src/host.vala',
    'legacy/src/osinfo.vala',
    'legacy/src/detect.vala',
    'legacy/src/machine.vala',
    'legacy/src/qemu_command.vala',
  )

  sources = core_sources + files(
    'legacy/src/qmp.vala',
    'legacy/src/backend.vala',
    'legacy/src/qemu_backend.vala',
    'legacy/src/libvirt_backend.vala',
    'legacy/src/manager.vala',
    'legacy/src/card.vala',
    'legacy/src/create.vala',
    'legacy/src/details.vala',
    'legacy/src/window.vala',
    'legacy/src/main.vala',
    'legacy/src/agent_intents.vala',
  )

  executable('singularity-machines',
    sources,
    vala_args: vala_args,
    c_args: config_c_args,
    dependencies: [gtk_dep, gee_dep, json_dep, gio_unix_dep, m_dep, libsingularity_dep],
    install: true
  )

  test_c_args = config_c_args
  test_deps = [dependency('gio-2.0'), gee_dep, json_dep]
  fixtures = meson.current_source_dir() / 'singularity-machines' / 'tests' / 'fixtures'

  config_test = executable('machines-config-test',
    core_sources + files('legacy/tests/config_test.vala'),
    vala_args: ['--pkg=posix'], c_args: test_c_args, dependencies: test_deps)
  test('config', config_test, env: ['FIXTURES=' + fixtures])

  osinfo_test = executable('machines-osinfo-test',
    core_sources + files('legacy/tests/osinfo_test.vala'),
    vala_args: ['--pkg=posix'], c_args: test_c_args, dependencies: test_deps)
  test('osinfo', osinfo_test, env: ['FIXTURES=' + fixtures])

  command_test = executable('machines-command-test',
    core_sources + files('legacy/tests/command_test.vala', 'legacy/src/libvirt_backend.vala', 'legacy/src/backend.vala', 'legacy/src/qemu_backend.vala', 'legacy/src/qmp.vala'),
    vala_args: ['--pkg=posix'], c_args: test_c_args, dependencies: test_deps + [gio_unix_dep])
  test('command', command_test, env: ['FIXTURES=' + fixtures])
elif foundation_binary == ''
  build_values = configuration_data()
  build_values.set_quoted('MACHINES_SYSCONFDIR', prefix / get_option('sysconfdir'))
  build_values.set_quoted('MACHINES_DATADIR', prefix / get_option('datadir'))
  build_values.set_quoted('MACHINES_DEFAULT_BACKEND', get_option('vm-backend'))
  build_values.set_quoted('MACHINES_DEFAULT_QEMU', get_option('qemu'))
  build_values.set_quoted('MACHINES_FIRMWARE_DIRS', get_option('firmware-dirs'))
  build_values.set_quoted('MACHINES_OSINFO_DIRS', get_option('osinfo-dirs'))
  build_values.set10('MACHINES_LIBVIRT', get_option('libvirt'))
  configure_file(output: 'singularity_machines_build.h', configuration: build_values)

  foundationc = find_program('foundationc')
  headers = run_command('pkg-config', '--cflags-only-I', 'gobject-2.0',
    check: true).stdout().strip()
  build_env = environment()
  build_env.prepend('CPATH', headers.replace('-I', '').replace(' ', ':'))
  build_env.prepend('CPATH', meson.current_build_dir())
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-machines', check: true)
  custom_target('singularity-machines',
    output: 'singularity-machines',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-machines',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    env: build_env,
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-machines',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

install_data('data/dev.sinty.machines.desktop',
  install_dir: get_option('datadir') / 'applications'
)

service_conf = configuration_data()
service_conf.set('bindir', prefix / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.machines.service.in',
  output: 'dev.sinty.machines.service',
  configuration: service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_data('data/dev.sinty.machines.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)

install_data('data/dev.sinty.machines.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)

install_data('data/icons/dev.sinty.machines.svg', 'data/icons/dev.sinty.machines-snapshot.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon-dev-sinty-machines',
    input: 'data/icons/iride/dev.sinty.machines/iride.json',
    output: 'dev.sinty.machines.iride',
    depend_files: files(
      'data/icons/iride/dev.sinty.machines/layers/000.svg',
      'data/icons/iride/dev.sinty.machines/layers/001.svg',
      'data/icons/iride/dev.sinty.machines/layers/002.svg',
      'data/icons/iride/dev.sinty.machines/layers/003.svg',
      'data/icons/iride/dev.sinty.machines/layers/004.svg',
      'data/icons/iride/dev.sinty.machines/layers/005.svg',
      'data/icons/iride/dev.sinty.machines/layers/006.svg',
      'data/icons/iride/dev.sinty.machines/layers/007.svg',
      'data/icons/iride/dev.sinty.machines/layers/008.svg',
      'data/icons/iride/dev.sinty.machines/layers/009.svg',
      'data/icons/iride/dev.sinty.machines/layers/010.svg',
      'data/icons/iride/dev.sinty.machines/layers/011.svg',
      'data/icons/iride/dev.sinty.machines/layers/012.svg',
      'data/icons/iride/dev.sinty.machines/layers/013.svg',
      'data/icons/iride/dev.sinty.machines/layers/014.svg',
      'data/icons/iride/dev.sinty.machines/layers/015.svg',
      'data/icons/iride/dev.sinty.machines/layers/016.svg',
      'data/icons/iride/dev.sinty.machines/layers/017.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride' / 'dev.sinty.machines', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

if iride.found()
  custom_target('iride-icon-dev-sinty-machines-snapshot',
    input: 'data/icons/iride/dev.sinty.machines-snapshot/iride.json',
    output: 'dev.sinty.machines-snapshot.iride',
    depend_files: files(
      'data/icons/iride/dev.sinty.machines-snapshot/layers/000.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/001.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/002.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/003.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/004.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/005.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/006.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/007.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/008.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/009.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/010.svg',
      'data/icons/iride/dev.sinty.machines-snapshot/layers/011.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride' / 'dev.sinty.machines-snapshot', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
