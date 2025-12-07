#include "tlistnode.h"
#include "tlist.h"
#include <iostream>
using namespace std;

int main()
{
	TList<char> abc;
	abc.PushEnd('a');
	abc.PushEnd('b');
	abc.PushEnd('c');

	for (TListIterator<char> i = abc.begin(); i != abc.end(); ++i)
	{
		cout << *i << endl;
	}
	return 0;
}