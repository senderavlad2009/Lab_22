#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#define E 2.718281828459
#define WIDTH 40
#define HEIGHT 20

//максимальный размер массива для дз
#define n_max 1000


typedef double (*ptr_func) (double); // объявление типа указателя на функцию
double Y(double x);
double V(double x);
double S(double x);
ptr_func select_func(int a);
double tab_func(ptr_func, double, double, double);
void plot_func(ptr_func,double,double);
double calculate(ptr_func prtf, double *x, int n);

int main() {
	setlocale(LC_ALL, "RUS");
	int menu_choice;
	int func_choice;
	ptr_func selected_func;
	double x1, xn, xk, h;

	do {
		printf("\t\tМЕНЮ\n");
		printf("1. Вычислсить значение функции\n");
		printf("2. Табулировать функцию\n");
		printf("3. Построить график функции\n");
		printf("4. Определить аргумент функции, в котором она меняет знак (Вариант 7)\n");
		printf("5. Выход\n");
		scanf("%d", &menu_choice);
		if (menu_choice < 1 || menu_choice > 5){
			printf("Неизвестный номер!\n");
			break;
		}
		if (menu_choice == 5) break;
		printf("Выберите функцию\n");
		printf("1. Y(x)\n");
		printf("2. V(x)\n");
		printf("3. S(x)\n");
		scanf("%d", &func_choice);
		if (func_choice != 1 && func_choice != 2 && func_choice != 3)
		{
			printf("Неизвестный номер!\n");
			break;
		}
		selected_func = select_func(func_choice);
		switch (menu_choice)
		{
		case 1:
		{
			printf("Введите x:\n");
			scanf("%lf", &x1);
			if (func_choice == 1 && x1 <= 0) printf("Ошибка, x должен быть положительным\n");
			else if (func_choice == 3 && x1 == -1) printf("Ошибка x не должен равняться -1\n");
			else printf("Значение функци равно %lf\n", selected_func(x1));
			break;
		}
		case 2:
		{
			printf("Введите xn, xk, h:\n");
			scanf("%lf%lf%lf", &xn, &xk, &h);
			if (h <= 0) printf("Шаг должен быть положительным!\n");
			else {
				printf("%lf\n", tab_func(selected_func, xn, xk, h));
				break;
			}
			break;
		}
		case 3:
		{
			printf("Введите начальное и конечное значения x:\n");
			scanf("%lf%lf", &xn, &xk);
			if (xn > xk)
			{
				printf("xn должно быть меньше xk\n");
				break;
			}
			else{
				plot_func(selected_func, xn, xk);
			}
			break;
		}
		case 4: {
			//массив для дз
			double x[n_max];

			//размер этого массива
			int len_mas;

			printf("Введите рамер массива:\n");
			scanf("%d", &len_mas);
			if (len_mas <= 0) {
				printf("ОШИБКА: количество элементов массива должно быть положительным!\n");
			}
			else {
				printf("Введите значения массива x:\n");
				for (int i = 0; i < len_mas; i++) {
					printf("x[%d] = ", i);
					scanf("%lf", &x1);
				}
			}
			switch (func_choice) {
			case 1: 
				if (calculate(Y, x, len_mas) == 0) printf("Функция не меняет знак\n");
				else printf("Функция меняет знак в точке %lf", calculate(Y, x, len_mas));
				break;
			case 2:
				if (calculate(V, x, len_mas) == 0) printf("Функция не меняет знак\n");
				else printf("Функция меняет знак в точке %lf", calculate(V, x, len_mas));
				break;
			case 3:
				if (calculate(S, x, len_mas) == 0) printf("Функция не меняет знак\n");
				else printf("Функция меняет знак в точке %lf", calculate(S, x, len_mas));
				break;
			}
			break;
		}	
		}
	} while (menu_choice != 5);
	return 0;
}

double Y(double x) {
	if (x > 0) return log(fabs(sqrt(x * x * x)));
	else return -1;
}

double V(double x) {
	if (x > 1) return sqrt(tan(x * x - 1)); 
	else if (x >= 0 && x <= 1) return -2 * x;
	else return pow(E, cos(x));
}

double S(double x) {
	if (x != -1) {
		double a = x - 1;
		double b = x + 1;
		double c = a / b;
		return c + (1.0 / 3.0 * pow(c, 3.0) + (1.0 / 5.0 * pow(c, 5.0) + (1.0 / 7.0 * pow(c, 7.0))));
	}
	else return -1;//при x = -1 происходит деление на ноль

}

// выбор функции Y, V, S
ptr_func select_func(int a) {
	switch (a)
	{
	case 1: return Y;
	case 2: return V;
	case 3: return S;
	}
}

double tab_func(ptr_func f, double xn, double xk, double h) {
	for (xn; xn <= xk; xn += h) {
		printf("%lf | %lf\n", xn, f(xn));
	}
}

void plot_func(ptr_func f, double xn, double xk)
{
	char screen[WIDTH][HEIGHT];
	//массив значений y для каждого x
	double x, y[WIDTH];
	double y0 = 0, y1 = 0;
	double hx, hy;
	int i, j;
	int Ox, Oy;
	hx = (xk - xn) / (WIDTH - 1); //шаг по оси x  
	for (i = 0, x = xn;i < WIDTH; ++i, x += hx) {
		y[i] = f(x);
		if (y[i] < y0) y0 = y[i];
		if (y[i] > y1) y1 = y[i];
	}
	hy = (y1 - y0) / (HEIGHT - 1); //шаг по оси y
	Oy = (int)(y1 / hy + 0.5);
	Ox = (int)((0. - xn) / hx + 0.5);

	for (j = 0; j < HEIGHT; ++j)//построение осей
	{
		for (i = 0; i < WIDTH; ++i)
		{
			if (i == Ox && j == Oy) screen[i][j] = '+';
			else if (i == Ox) screen[i][j] = '|';
			else if (j == Oy) screen[i][j] = '-';
			else screen[i][j] = ' ';
		}
	}

	for (i = 0;i < WIDTH; ++i) {
		j = (int)((y1 - y[i]) / hy + 0.5);
		screen[i][j] = '*';
	}

	for (j = 0;j < HEIGHT; ++j) {
		for (i = 0;i < WIDTH; ++i) putchar(screen[i][j]);
		putchar('\n');
	}
}


//поиска аргумента при котором функция(Y,V,S) меняет знак
double calculate(ptr_func prtf, double* x, int n) {
	int s = 0;
	for (int i = 1; i < n - 1; i++) {
		if (prtf(x[i - 1]) < 0 && prtf(x[i] == 0) && prtf(x[i + 1]) > 0) {
			s += 1;
			return x[i];
		}
	}
	if (s == 0) return 0;
}