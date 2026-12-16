shm_test = executable(
	'test-screencast-shm',
	files(
		'test_screencast_shm.c',
		'../src/screencast/shm.c',
		'../src/core/string_util.c',
	),
	include_directories: include_directories('../include'),
	dependencies: [rt],
)

test('screencast shm memfd', shm_test)

memfd_failure_injector = shared_module(
	'test-fail-memfd',
	'fail_memfd.c',
	install: false,
)
fallback_env = environment()
fallback_env.set('LD_PRELOAD', memfd_failure_injector.full_path())
test(
	'screencast shm fallback',
	shm_test,
	args: ['fallback'],
	depends: [memfd_failure_injector],
	env: fallback_env,
)
