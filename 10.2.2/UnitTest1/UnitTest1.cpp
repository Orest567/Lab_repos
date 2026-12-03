#include "pch.h"
#include "CppUnitTest.h"

#define main f_main
#include "../10.2.2/Source.cpp"
#undef main

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestSimpleSpecialty)
		{
			Assert::AreEqual("Informatyka", GetSpecialtyName(INFORMATICS));
		}
	};
}