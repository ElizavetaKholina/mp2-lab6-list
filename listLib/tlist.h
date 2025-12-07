#pragma once

#include "tlistnode.h"
#include <iostream>
using namespace std;

template<class T>
class TListIterator;

template <class T>
class TList
{
protected:
	TListNode<T>* head;
	size_t size;
public:
	TList();
	TList(const TList& l);
	TList(TList&& l);
	~TList();
  
	size_t GetSize();

	void PushEnd(T elem);
	void PushStart(T elem);
	void PushAfter(T elem, size_t index);

	void PopStart();
	void PopEnd();
	void Pop(size_t index);

	bool IsEmpty();
	
	TList operator+(const TList& l);

	TList& operator=(const TList& l);
	TList& operator=(TList&& l);

	bool operator==(const TList& l);
	bool operator!=(const TList& l);

	T& operator[](size_t index);

	TListIterator<T> begin();
	TListIterator<T> end();

	template<class T>
	friend istream& operator>>(istream& istr, TList<T>& l);

	template<class T>
	friend ostream& operator<<(ostream& ostr, const TList<T>& l);

	friend class TListIterator<T>;
};

template<class T>
inline TList<T>::TList()
{
	head = nullptr;
	size = 0;
}

template<class T>
inline TList<T>::TList(const TList& l)
{
	head = nullptr;
	size = 0;

	TListNode<T>* helphead = l.head;
	if (helphead != nullptr)
	{
		do
		{
			PushEnd(helphead->GetValue());
			helphead = helphead->GetRight();
		} while (helphead != l.head);
	}
}

template<class T>
inline TList<T>::TList(TList&& l)
{
	size = l.size;
	head = l.head;

	l.size = 0;
	l.head = nullptr;
}

template<class T>
inline TList<T>::~TList()
{
	while (head != nullptr)
	{
		PopStart();
	}
}

template<class T>
inline size_t TList<T>::GetSize()
{
	return size;
}

template<class T>
inline void TList<T>::PushEnd(T elem)
{
	TListNode<T>* newListNode = new TListNode<T>(elem);

	if (head == nullptr)
	{
		head = newListNode;
		head->SetLeft(head);
		head->SetRight(head);
	}
	else
	{
		TListNode<T>* tail = head->GetLeft();

		newListNode->SetLeft(tail);
		newListNode->SetRight(head);

		tail->SetRight(newListNode);
		head->SetLeft(newListNode);
	}
	size++;
}

template<class T>
inline void TList<T>::PushStart(T elem)
{
	PushEnd(elem);
	head = head->GetLeft();
}

template<class T>
inline void TList<T>::PushAfter(T elem, size_t index)
{
	if (index >= size)
	{
		throw "index >= size";
	}

	TListNode<T>* helpListNode = nullptr;

	if (index == 0)
	{
		helpListNode = head;
	}
	else if (index == size - 1)
	{
		helpListNode = head->GetLeft();
	}
	else
	{
		helpListNode = head;
		for (size_t i = 0; i < index; i++)
		{
			helpListNode = helpListNode->GetRight();
		}
	}
	TListNode<T>* newListNode = new TListNode<T>(elem);
	TListNode<T>* nextListNode = helpListNode->GetRight();

	newListNode->SetLeft(helpListNode);
	newListNode->SetRight(nextListNode);

	helpListNode->SetRight(newListNode);
	nextListNode->SetLeft(newListNode);

	size++;
}

template<class T>
inline void TList<T>::PopStart()
{
	if (head == nullptr)
	{
		throw "head == nullptr";
	}
	else if (size == 1)
	{
		delete head;
		head = nullptr;
	}
	else
	{
		TListNode<T>* head2 = head->GetRight();
		TListNode<T>* tail = head->GetLeft();

		head2->SetLeft(tail);
		tail->SetRight(head2);

		delete head;
		head = head2;
	}
	size--;
}

template<class T>
inline void TList<T>::PopEnd()
{
	if (head == nullptr)
	{
		throw "head == nullptr";
	}
	else if (size == 1)
	{
		delete head;
		head = nullptr;
	}
	else
	{
		TListNode<T>* tail = head->GetLeft();
		TListNode<T>* tail2 = tail->GetLeft();

		tail2->SetRight(head);
		head->SetLeft(tail2);

		delete tail;
		tail = nullptr;
	}
	size--;
}

template<class T>
inline void TList<T>::Pop(size_t index)
{
	if (index >= size)
	{
		throw "index >= size";
	}
	if (index == 0)
	{
		PopStart();
		return;
	}
	else if (index == size - 1)
	{
		PopEnd();
		return;
	}
	else
	{
		TListNode<T>* helpListNode = nullptr;
		helpListNode = head;
		for (size_t i = 0; i < index; i++)
		{
			helpListNode = helpListNode->GetRight();
		}
		TListNode<T>* beforeListNode = helpListNode->GetLeft();
		TListNode<T>* afterListNode = helpListNode->GetRight();

		delete helpListNode;
		helpListNode = nullptr;

		beforeListNode->SetRight(afterListNode);
		afterListNode->SetLeft(beforeListNode);

		size--;
	}	
}

template<class T>
inline bool TList<T>::IsEmpty()
{
	return size == 0;
}

template<class T>
inline TList<T> TList<T>::operator+(const TList<T>& l)
{
	TList<T> res = *this;
	TListNode<T>* helphead = l.head;
	if (helphead != nullptr)
	{
		do
		{
			res.PushEnd(helphead->GetValue());
			helphead = helphead->GetRight();
		} while (helphead != l.head);
	}
	return res;
}

template<class T>
inline TList<T>& TList<T>::operator=(const TList<T>& l)
{
	if (this != &l)
	{
		while (head != nullptr)
		{
			PopStart();
		}
		TListNode<T>* helphead = l.head;
		if (helphead != nullptr)
		{
			do
			{
				PushEnd(helphead->GetValue());
				helphead = helphead->GetRight();
			} while (helphead != l.head);
		}
	}
	return *this;
}

template<class T>
inline TList<T>& TList<T>::operator=(TList<T>&& l)
{
	if (this != &l)
	{
		while (head != nullptr)
		{
			PopStart();
		}
		size = l.size;
		head = l.head;

		l.size = 0;
		l.head = nullptr;
	}
	return *this;
}

template<class T>
inline bool TList<T>::operator==(const TList& l)
{
	if (size != l.size)
	{
		return false;
	}
	if (head == nullptr && l.head == nullptr)
	{
		return true;
	}

	TListNode<T>* helphead = head;
	TListNode<T>* lhelphead = l.head;

	for (size_t i = 0; i < size; i++)
	{
		if (helphead->GetValue() != lhelphead->GetValue())
		{
			return false;
		}
		helphead = helphead->GetRight();
		lhelphead = lhelphead->GetRight();
	}
	return true;
}

template<class T>
inline bool TList<T>::operator!=(const TList& l)
{
	return !(*this == l);
}

template<class T>
inline T& TList<T>::operator[](size_t index)
{
	if (index >= size)
	{
		throw "index >= size";
	}
	TListNode<T>* helphead = head;
	for (size_t i = 0; i < index; i++)
	{
		helphead = helphead->GetRight();
	}
	return helphead->GetValue();
}

template<class T>
inline istream& operator>>(istream& istr, TList<T>& l)
{
	size_t size_;
	istr >> size_;

	for (size_t i = 0; i < size_; i++)
	{
		T elem;
		istr >> elem;
		l.PushEnd(elem);
	}
	return istr;
}

template<class T>
inline ostream& operator<<(ostream& ostr, const TList<T>& l)
{
	if (l.head == nullptr)
	{
		ostr << "List is empty" << endl;
		return ostr;
	}
	TListNode<T>* helphead = l.head;
	for (size_t i = 0; i < l.size; i++)
	{
		ostr << helphead->GetValue() << " ";
		helphead = helphead->GetRight();
	}
	ostr << endl;
	return ostr;
}

template<class T>
TListIterator<T> TList<T>::begin()
{
	return TListIterator<T>(*this, head);
}

template<class T>
TListIterator<T> TList<T>::end()
{
	return TListIterator<T>(*this, nullptr);
}

template <class T>
class TListIterator
{
protected:
	TList<T>& list;
	TListNode<T>* cur;
public:
	TListIterator(TList<T>& list_, TListNode<T>* cur_);
	TListIterator(const TListIterator<T>& li);

	T& operator*();
	TListIterator<T>& operator ++();

	bool operator !=(const TListIterator<T>& li);
};

template<class T>
inline TListIterator<T>::TListIterator(TList<T>& list_, TListNode<T>* cur_): list(list_), cur(cur_)
{
}

template<class T>
inline TListIterator<T>::TListIterator(const TListIterator<T>& li): list(li.list), cur(li.cur)
{
}

template<class T>
T& TListIterator<T>:: operator*()
{
	if (cur == nullptr)
	{
		throw "cur == nullptr";
	}
	return cur->GetValue();
}

template<class T>
TListIterator<T>& TListIterator<T>:: operator++()
{
	if (cur == nullptr)
	{
		throw "cur == nullptr";
	}
	if (cur->GetRight() == list.head)
	{
		cur = nullptr;
	}
	else
	{
		cur = cur->GetRight();
	}
	return *this;
}

template<class T>
inline bool TListIterator<T>::operator!=(const TListIterator<T>& li)
{
	return !((&list == &li.list)&&(cur == li.cur));
}