struct ll_node_t {
	int value;
	void *next;
	void* prev;
};
struct ll_t {
	struct ll_node_t* head;
	struct ll_node_t* tail;
	cbuild_ll_define_alloc();
};
int main(void) {
	struct ll_t ll = {0};
	cbuild_ll_append(&ll, 1); struct ll_node_t* i1 = ll.tail;
	cbuild_ll_append(&ll, 2); struct ll_node_t* i2 = ll.tail;
	TEST_ASSERT_EQ(i1->value, 1,
		"Wrong value for first node"TEST_EXPECT_MSG(d), 1, i1->value);
	TEST_ASSERT_EQ(i2->value, 2,
		"Wrong value for second node"TEST_EXPECT_MSG(d), 2, i2->value);
	TEST_ASSERT_EQ(i1->next, i2,
		"Wrong 'next' value in first node"TEST_EXPECT_MSG(p), i2, i1->next);
	TEST_ASSERT(i1->prev == NULL,
		"Non-null 'prev' value in first node.");
	TEST_ASSERT_EQ(i2->prev, i1,
		"Wrong 'prev' value in second node"TEST_EXPECT_MSG(p),
		i1, i2->prev);
	TEST_ASSERT(i2->next == NULL,
		"Non-null 'next' value in second node.");
	cbuild_ll_clean(&ll);
}
