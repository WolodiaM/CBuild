int main(void) {
	cbuild_pool_alloc_t pool = cbuild_pool_alloc_new(sizeof(int), 2,
		cbuild_pool_alloc_nop, cbuild_pool_alloc_nop);
	int* i1 = cbuild_pool_alloc_malloc(&pool); *i1 = 1;
	int* i2 = cbuild_pool_alloc_malloc(&pool); *i2 = 2;
	int* i3 = cbuild_pool_alloc_malloc(&pool); *i3 = 3;
	cbuild_pool_alloc_free(&pool, i1);
	TEST_ASSERT_EQ(pool.allocated[0], 0b00000110,
		"Wrong allocator bitmap after allocations"TEST_EXPECT_RMSG("0b%08b"),
								0b00000110, pool.allocated[0]);
	TEST_ASSERT_EQ(*i2, 2, "Second allocation lost"TEST_EXPECT_MSG(d), 2, *i2);
	TEST_ASSERT_EQ(*i3, 3, "Third allocation lost"TEST_EXPECT_MSG(d), 3, *i3);
	cbuild_pool_alloc_reset(&pool);
	return 0;
}
