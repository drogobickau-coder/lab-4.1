#include "pch.h"
#include "CppUnitTest.h"
#include <sstream>
#include <typeinfo>
#include <string>

#include "../lab-4.1/List.h"
#include "../lab-4.1/List.cpp"
#include "../lab-4.1/LinearList.h"
#include "../lab-4.1/LinearList.cpp"
#include "../lab-4.1/CircularList.h"
#include "../lab-4.1/CircularList.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestLinearList)
		{
			int init[] = { 10, 20, 30 };
			List* list = new LinearList(init, 3);

			Assert::AreEqual(3, list->getSize());
			Assert::IsFalse(list->isEmpty());
			Assert::IsFalse(list->isCircularLink());

		
			Assert::IsTrue(list->remove(20));
			Assert::AreEqual(2, list->getSize());
			Assert::IsFalse(list->remove(999));

		
			list->insert(40);
			Assert::AreEqual(3, list->getSize());

			
			std::ostringstream out;
			out << *list;
			Assert::IsTrue(out.str().find("10 -> 30 -> 40 -> NULL") != std::string::npos);

			
			std::istringstream in("2 5 15");
			in >> *list;
			Assert::AreEqual(2, list->getSize());

			
			Assert::IsTrue(list->remove(5));
			Assert::IsTrue(list->remove(15));
			Assert::IsTrue(list->isEmpty());

			delete list;
		}

		
		TEST_METHOD(TestCircularList)
		{
			List* list = new CircularList();

			// Введення елементів через operator>>
			std::istringstream in("3 7 14 21");
			in >> *list;

			Assert::AreEqual(3, list->getSize());
			Assert::IsTrue(list->isCircularLink());

			// Виключення голови має зберегти кільцевий зв'язок
			Assert::IsTrue(list->remove(7));
			Assert::AreEqual(2, list->getSize());
			Assert::IsTrue(list->isCircularLink());

			// Виключення хвоста має зберегти кільцевий зв'язок
			Assert::IsTrue(list->remove(21));
			Assert::AreEqual(1, list->getSize());
			Assert::IsTrue(list->isCircularLink());

			// Виключення останнього елемента
			Assert::IsTrue(list->remove(14));
			Assert::IsTrue(list->isEmpty());
			Assert::IsFalse(list->isCircularLink());

			delete list;
		}

		// Перевірка поліморфного масиву, методу insertMany та RTTI
		TEST_METHOD(TestPolymorphismAndRTTI)
		{
			List* lists[2];
			lists[0] = new LinearList();
			lists[1] = new CircularList();

			// Перевірка справжнього типу через RTTI
			Assert::IsTrue(typeid(*lists[0]) == typeid(LinearList));
			Assert::IsTrue(typeid(*lists[1]) == typeid(CircularList));

			int values[] = { 1, 2, 3, 4 };
			for (int i = 0; i < 2; ++i)
			{
				lists[i]->insertMany(values, 4);
				Assert::AreEqual(4, lists[i]->getSize());
			}

			Assert::IsFalse(lists[0]->isCircularLink());
			Assert::IsTrue(lists[1]->isCircularLink());

			delete lists[0];
			delete lists[1];
		}
	};
}