#include <iostream>
#include <iomanip>
#include <Windows.h>

double f(double t)
{
	return -2 * pow(t, 2) + 8 * t - 7;
}

double f1(double t) 
{
	return -2.0 * t * t + 8.0 * t + 2.0;
}

double trapecia(double a, double b, int n) 
{
	double h = (b - a) / n;
	double sum = (f1(a) + f1(b)) / 2.0;

	for (int i = 1; i < n; ++i) 
	{
		double x = a + i * h;
		sum += f1(x);
	}

	return sum * h;
}

void part1()
{
	system("cls");
	double t[4]{ 0, 1, 2, 3 };
	double E[4]{ 2, 8, 10, 8 };
	double pdk = 9;

	const int size = 4;
	double a[size];
	double div_diff[size];
	double X = 1.5;


	for (int i = 0; i < size; i++)
	{
		div_diff[i] = E[i];
	}
	a[0] = div_diff[0];

	for (int k = 1; k < size; k++)
	{
		for (int i = 0; i < size - k; i++)
		{
			div_diff[i] = ((div_diff[i + 1] - div_diff[i]) / (t[i + k] - t[i]));
		}
		a[k] = div_diff[0];
	}
	double result = 0;
	double multiplier = 1;
	for (int i = 0; i < size; i++)
	{
		result += a[i] * multiplier;
		multiplier *= (X - t[i]);
	}

	std::cout << "Коэффициенты многочлена Ньютона:\n";
	for (int i = 0; i < size; i++)
	{
		std::cout << "a[" << i << "] = " << a[i] << "\n";
	}
	std::cout << "\n";

	std::cout << "Интерполяция в точке 1.5: " << result << "\n\n";
}

void part2()
{
	system("cls");
	int n = 1;
	double a = 1, b = 2;
	
	double c = 0;
	std::cout << "f(x) = -2t^2 + 8t - 7\n\n";
	std::cout << "Выполнение 3 итераций методом половинного деления\n\n";

	std::cout << "Отрезок: [" << a << ";" << b << "]\n\n";
	for (int i = 1; i < 4; i++)
	{
		c = (a + b) / 2;
		std::cout << "C = " << c << "\n";
		std::cout << "f(C) = " << f(c) << "\n";
		if (f(c) * f(a) < 0)
		{
			b = c;
			std::cout << "Итерация " << i << ": [" << a << ";" << b << "] \n";
				
		}
		else if (f(c) * f(b) < 0)
		{
			a = c;
			std::cout << "Итерация " << i << ": [" << a << ";" << b << "] \n";
			
		}
	}

	double root = (a + b) / 2.0;
	double error = (b - a) / 2.0;

	std::cout << "\nмомент превышения ПДК: " << root << " час\n";
	std::cout << "Погрешность вычисления: " << error << "\n\n";
	
	std::cout << "\n\n";
}

void part3()
{
	system("cls");
	double a = 0; 
	double b = 3; 
	int n1 = 3;
	int n2 = 6;

	double I3 = trapecia(a, b, n1);
	double I6 = trapecia(a, b, n2);

	double runge = std::fabs(I6 - I3) / 3.0;
	double I_refined = I6 + (I6 - I3) / 3.0;

	std::cout << "Число разбиений n1 = " << n1 << " (шаг h = " << (b - a) / n1 << "): I_3 = " << I3 << "\n";
	std::cout << "Число разбиений n2 = " << n2 << " (шаг h = " << (b - a) / n2 << "): I_6 = " << I6 << "\n";
	std::cout << "Погрешность по правилу Рунге: " << runge << "\n";
	std::cout << "Уточненное значение интеграла: " << I_refined << "\n";
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);


	int choose = 0;

	while (true)
	{
		system("cls");
		std::cout << "\n\n\t\tПрактическая\n\n";
		std::cout << "1. Задание1 реализация интерполяции\n\n";
		std::cout << "2. Задание2 Поиск момента превышения ПДК\n\n";
		std::cout << "3. Задание3 реализация трапеции и правило рунге\n\n";
		std::cout << "0. Выход\n\n";
		std::cout << "Ввод: ";
		std::cin >> choose;
		if (choose == 1)
		{
			std::cout << "\n";
			part1();
			system("pause");
		}
		else if (choose == 2)
		{
			std::cout << "\n";
			part2();
			system("pause");
		}
		else if (choose == 3)
		{
			std::cout << "\n";
			part3();
			system("pause");
		}
		else if (choose == 0)
		{
			system("cls");
			std::cout << "\n\n\t\tПака\n\n";
			break;
		}
		else
		{
			std::cout << "\n";
			std::cout << "Неправильный число ввёл\n\n";
			Sleep(1500);
		}

	}
	
    return 0;
}