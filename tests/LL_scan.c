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
	cbuild_ll_append(&ll, 1);
	cbuild_ll_append(&ll, 2);
	cbuild_ll_append(&ll, 3); struct ll_node_t* i3 = ll.tail;
	cbuild_ll_append(&ll, 4);
	cbuild_ll_append(&ll, 5);
	cbuild_ll_append(&ll, 6);
	cbuild_ll_append(&ll, 7);
	cbuild_ll_append(&ll, 8);
	cbuild_ll_append(&ll, 9);
	struct ll_node_t* e3 = cbuild_ll_get(&ll, 2);
	TEST_ASSERT_EQ(
		e3, i3,
		"Wrong second element found for linked list"TEST_EXPECT_MSG(p),
		i3, e3);
	int i = 1;
	cbuild_ll_foreach (&ll, n) {
		TEST_ASSERT_EQ(n->value, i,
			"Wrong value at index %d"TEST_EXPECT_MSG(d),
			i - 1, i, n->value);
		i++;
	}
	cbuild_ll_clean(&ll);
}
