#include "tlist.h"
#include "gtest/gtest.h"

TEST(TList, can_create_list)
{
	ASSERT_NO_THROW(TList<char> list);
}

TEST(TList, can_create_copied_list)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');

	ASSERT_NO_THROW(TList<char> list1(list));
}

TEST(TList, copied_list_is_equal_to_source_one)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');
	list.PushEnd('c');

	TList<char> list1(list);

	EXPECT_EQ(list.GetSize(), list1.GetSize());

	EXPECT_EQ('a', list1[0]);
	EXPECT_EQ('b', list1[1]);
	EXPECT_EQ('c', list1[2]);
}

TEST(TList, copied_list_has_its_own_memory)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');

	TList<char> list1(list);
	list1.PopStart();

	EXPECT_EQ(list.GetSize(), 2); 
	EXPECT_EQ(list1.GetSize(), 1);
}

TEST(TList, can_get_size)
{
	TList<char> list;
	EXPECT_EQ(0, list.GetSize());

	list.PushEnd('a');
	EXPECT_EQ(1, list.GetSize());

	list.PushEnd('b');
	EXPECT_EQ(2, list.GetSize());
}

TEST(TList, can_push_start)
{
	TList<char> list;
	list.PushStart('a');
	list.PushStart('b');
	list.PushStart('c');

	EXPECT_EQ('c', list[0]);
	EXPECT_EQ('b', list[1]);
	EXPECT_EQ('a', list[2]);
}

TEST(TList, can_push_end)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');
	list.PushEnd('c');

	EXPECT_EQ('a', list[0]);
	EXPECT_EQ('b', list[1]);
	EXPECT_EQ('c', list[2]);
}

TEST(TList, can_pop_start)
{
	TList<char> list;
	list.PushStart('a');
	list.PushStart('b');
	list.PushStart('c');

	list.PopStart();

	EXPECT_EQ('b', list[0]);
	EXPECT_EQ('a', list[1]);
	EXPECT_EQ(2, list.GetSize());
}

TEST(TList, can_pop_end)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');
	list.PushEnd('c');

	list.PopEnd();

	EXPECT_EQ('a', list[0]);
	EXPECT_EQ('b', list[1]);
	EXPECT_EQ(2, list.GetSize());
}

TEST(TList, throws_when_pop_from_empty_list)
{
	TList<char> list;
	ASSERT_ANY_THROW(list.PopStart());
	ASSERT_ANY_THROW(list.PopEnd());
}

TEST(TList, can_detect_empty_list)
{
	TList<char> list;
	EXPECT_TRUE(list.IsEmpty());

	list.PushEnd('a');
	EXPECT_FALSE(list.IsEmpty());

	list.PopStart();
	EXPECT_TRUE(list.IsEmpty());
}

TEST(TList, can_push_after_position)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');

	ASSERT_NO_THROW(list.PushAfter('c', 0));

	EXPECT_EQ('a', list[0]);
	EXPECT_EQ('c', list[1]);
	EXPECT_EQ('b', list[2]);
}

TEST(TList, can_pop_at_position)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');
	list.PushEnd('c');

	ASSERT_NO_THROW(list.Pop(1));

	EXPECT_EQ(2, list.GetSize());
	EXPECT_EQ('a', list[0]);
	EXPECT_EQ('c', list[1]);
}

TEST(TList, can_assign_lists_of_equal_length)
{
	TList<char> list1;
	list1.PushEnd('a');
	list1.PushEnd('b');

	TList<char> list2;
	list2.PushEnd('c');
	list2.PushEnd('d');

	ASSERT_NO_THROW(list2 = list1);

	EXPECT_EQ(list1.GetSize(), list2.GetSize());
	EXPECT_EQ('a', list2[0]);
	EXPECT_EQ('b', list2[1]);
}

TEST(TList, can_assign_lists_of_different_length)
{
	TList<char> list1;
	list1.PushEnd('a');
	list1.PushEnd('b');

	TList<char> list2;
	list2.PushEnd('c');

	ASSERT_NO_THROW(list2 = list1);

	EXPECT_EQ(2, list2.GetSize());
}

TEST(TList, can_assign_list_to_itself)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');

	ASSERT_NO_THROW(list = list);

	EXPECT_EQ(2, list.GetSize());
	EXPECT_EQ('a', list[0]);
	EXPECT_EQ('b', list[1]);
}

TEST(TList, compare_equal_lists_return_true)
{
	TList<char> list1;
	list1.PushEnd('a');
	list1.PushEnd('b');

	TList<char> list2;
	list2.PushEnd('a');
	list2.PushEnd('b');

	EXPECT_TRUE(list1 == list2);
}

TEST(TList, compare_list_with_itself_return_true)
{
	TList<char> list;
	list.PushEnd('a');
	list.PushEnd('b');

	EXPECT_TRUE(list == list);
}

TEST(TList, lists_with_different_elements_are_not_equal)
{
	TList<char> list1;
	list1.PushEnd('a');
	list1.PushEnd('b');

	TList<char> list2;
	list2.PushEnd('c');
	list2.PushEnd('d');

	EXPECT_FALSE(list1 == list2);
}

TEST(TList, lists_with_different_sizes_are_not_equal)
{
	TList<char> list1;
	list1.PushEnd('a');
	list1.PushEnd('b');

	TList<char> list2;
	list2.PushEnd('c');

	EXPECT_FALSE(list1 == list2);
}