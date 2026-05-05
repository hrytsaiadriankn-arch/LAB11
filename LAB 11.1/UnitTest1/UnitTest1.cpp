#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>

#include "D:/LAB 11.1/Project1/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// оголошення функцій (якщо вони в іншому файлі)
void AnalyzeBIN(const char* fname, int& min, int& max, double& avg);
void WriteResult(const char* gname, double avgMinMax, double avgAll);

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestAnalyzeBIN)
		{
			const char* testFile = "test.bin";

			// створюємо тестовий файл вручну
			std::ofstream f(testFile, std::ios::binary);
			int data[] = { 2, 4, 6, 8 };
			for (int i = 0; i < 4; i++)
			{
				f.write((char*)&data[i], sizeof(int));
			}
			f.close();

			int min, max;
			double avg;

			AnalyzeBIN(testFile, min, max, avg);

			Assert::AreEqual(2, min);
			Assert::AreEqual(8, max);
			Assert::AreEqual(5.0, avg); // (2+4+6+8)/4 = 5
		}

		TEST_METHOD(TestWriteResult)
		{
			const char* resultFile = "result.bin";

			double avgMinMax = 5.0;
			double avgAll = 4.0;

			WriteResult(resultFile, avgMinMax, avgAll);

			// читаємо назад
			std::ifstream g(resultFile, std::ios::binary);
			double a, b;
			g.read((char*)&a, sizeof(double));
			g.read((char*)&b, sizeof(double));
			g.close();

			Assert::AreEqual(5.0, a);
			Assert::AreEqual(4.0, b);
		}
	};
}