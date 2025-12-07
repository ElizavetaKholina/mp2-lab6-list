#include "tlistnode.h"
#include "gtest/gtest.h"

TEST(TListNode, can_create_node)
{
	ASSERT_NO_THROW(TListNode<char> node);
}

TEST(TListNode, can_create_node_with_value)
{
	ASSERT_NO_THROW(TListNode<char> node('a'));
}

TEST(TListNode, can_get_value_from_node)
{
	TListNode<char> node('a');
	EXPECT_EQ('a', node.GetValue());
}

TEST(TListNode, can_set_value_in_node)
{
	TListNode<char> node('a');
	node.SetValue('b');
	EXPECT_EQ('b', node.GetValue());
}

TEST(TListNode, default_left_and_right_pointer_is_nullptr)
{
	TListNode<char> node('a');
	EXPECT_EQ(nullptr, node.GetLeft());
	EXPECT_EQ(nullptr, node.GetRight());
}

TEST(TListNode, copy_constructor_copies_value)
{
	TListNode<char> node('a');
	TListNode<char> node1(node);

	EXPECT_EQ(node.GetValue(), node1.GetValue());
}

TEST(TListNode, can_create_different_type_nodes)
{
	ASSERT_NO_THROW(TListNode<char> node('a'));
	ASSERT_NO_THROW(TListNode<double> node(1.23));
	ASSERT_NO_THROW(TListNode<int> node(5));
	ASSERT_NO_THROW(TListNode<std::string> node("aaa"));
}
