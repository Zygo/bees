#include "tests.h"

#include <cassert>
#include <cstdlib>
#include <string>

#include <sys/wait.h>

static
int
run_bees(const char *args)
{
	std::string cmd = std::string("../bin/bees ") + args + " >/dev/null 2>&1";
	const int status = std::system(cmd.c_str());
	assert(status != -1);
	return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static
void
test_cli_unrecognized_option_exits_nonzero()
{
	// An unknown option is a fatal usage error at every log level.
	assert(run_bees("-v 6 --badopt /nonexistent") == EXIT_FAILURE);
	assert(run_bees("--badopt /nonexistent") == EXIT_FAILURE);
	assert(run_bees("-v 6 -Z /nonexistent") == EXIT_FAILURE);
}

static
void
test_cli_help_still_exits_zero()
{
	assert(run_bees("-h") == EXIT_SUCCESS);
}

int
main(int, char**)
{
	RUN_A_TEST(test_cli_unrecognized_option_exits_nonzero());
	RUN_A_TEST(test_cli_help_still_exits_zero());

	exit(EXIT_SUCCESS);
}
