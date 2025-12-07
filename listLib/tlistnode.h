#pragma once

template <class T>
class TListNode
{
protected:
	T* value;
	TListNode<T>* left;
	TListNode<T>* right;
public:
	TListNode();
	TListNode(const T& value_);
	TListNode(const TListNode& ln);
	TListNode(TListNode&& ln);
	~TListNode();

	T& GetValue();
	TListNode<T>* GetRight();
	TListNode<T>* GetLeft();

	void SetValue(const T& value_);
	void SetRight(TListNode<T>* right_);
	void SetLeft(TListNode<T>* left_);
};

template<class T>
inline TListNode<T>::TListNode()
{
	value = nullptr;
	left = nullptr;
	right = nullptr;
}

template<class T>
inline TListNode<T>::TListNode(const T& value_)
{
	value = new T(value_);
	left = nullptr;
	right = nullptr;
}

template<class T>
inline TListNode<T>::TListNode(const TListNode& ln)
{
	if (ln.value != nullptr)
	{
		value = new T(*(ln.value));
	}
	else
	{
		value = nullptr;
	}
	left = nullptr;
	right = nullptr;
}

template<class T>
inline TListNode<T>::TListNode(TListNode&& ln)
{
	value = ln.value;
	right = ln.right;
	left = ln.left;

	ln.value = nullptr;
	ln.right = nullptr;
	ln.left = nullptr;
}

template<class T>
inline TListNode<T>::~TListNode()
{
	if (value != nullptr)
	{
		delete value;
		value = nullptr;
	}
	left = nullptr;
	right = nullptr;
}

template<class T>
inline T& TListNode<T>::GetValue()
{
	if (value == nullptr)
	{
		throw "value == nullptr";
	}
	return *value;
}

template<class T>
inline TListNode<T>* TListNode<T>::GetRight()
{
	return right;
}

template<class T>
inline TListNode<T>* TListNode<T>::GetLeft()
{
	return left;
}

template<class T>
inline void TListNode<T>::SetValue(const T& value_)
{
	if (value != nullptr)
	{
		delete value;
		value = nullptr;
	}
	value = new T(value_);
}

template<class T>
inline void TListNode<T>::SetRight(TListNode<T>* right_)
{
	right = right_;
}

template<class T>
inline void TListNode<T>::SetLeft(TListNode<T>* left_)
{
	left = left_;
}