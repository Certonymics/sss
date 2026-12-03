/*
 * When the random source fails, share creation must fail and leave nothing
 * of the key in the output. This test supplies its own `randombytes`, so the
 * library's one is not linked in.
 */
#include "hazmat.h"
#include "sss.h"
#include <assert.h>
#include <stddef.h>
#include <string.h>

static int fail_rng = 0;

int randombytes(void *buf, size_t n);
int randombytes(void *buf, size_t n)
{
	if (fail_rng) return -1;
	/* Not random; enough for the success path of this test */
	memset(buf, 0x5a, n);
	return 0;
}


static int all_zero(const void *buf, size_t len)
{
	const uint8_t *p = buf;
	size_t i;
	for (i = 0; i < len; i++) {
		if (p[i] != 0) return 0;
	}
	return 1;
}


static void test_keyshares_fail(void)
{
	uint8_t key[32];
	sss_Keyshare key_shares[255];
	memset(key, 0xa5, sizeof(key));

	fail_rng = 1;
	memset(key_shares, 0xff, sizeof(key_shares));
	assert(sss_create_keyshares(key_shares, key, 3, 2) == -1);
	assert(all_zero(key_shares, 3 * sizeof(sss_Keyshare)));

	memset(key_shares, 0xff, sizeof(key_shares));
	assert(sss_create_keyshares(key_shares, key, 255, 255) == -1);
	assert(all_zero(key_shares, sizeof(key_shares)));

	fail_rng = 0;
	assert(sss_create_keyshares(key_shares, key, 3, 2) == 0);
}


static void test_shares_fail(void)
{
	uint8_t data[sss_MLEN];
	sss_Share shares[5];
	memset(data, 0xa5, sizeof(data));

	fail_rng = 1;
	memset(shares, 0xff, sizeof(shares));
	assert(sss_create_shares(shares, data, 5, 3) == -1);
	assert(all_zero(shares, sizeof(shares)));

	fail_rng = 0;
	assert(sss_create_shares(shares, data, 5, 3) == 0);
}


int main(void)
{
	test_keyshares_fail();
	test_shares_fail();
	return 0;
}
