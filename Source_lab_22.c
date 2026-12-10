#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#define E 2.718281828459
#define WIDTH 40
#define HEIGHT 20


typedef double (*ptr_func) (double); // объявление типа указателя на функцию
double Y(double x);
double V(double x);
double S(double x);
ptr_func select_func(int a);
double tab_func(ptr_func, double, double, double);
void plot_func(ptr_func,double,double);
void calculate(ptr_func prtf, double, int);

int main() {
	setlocale(LC_ALL, "RUS");
	int menu_choice;
	int func_choice;
	ptr_func selected_func;
	double x, xn, xk, h;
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
			scanf("%lf", &x);
			printf("Значение функци равно %lf\n", selected_func(x));
			break;
		}
		case 2:
		{
			printf("Введите xn, xk, h:\n");
			scanf("%lf%lf%lf", &xn, &xk, &h);
			printf("%lf\n", tab_func(selected_func, xn, xk, h));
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
			printf("Введите x и шаг:\n");
			scanf("%lf %lf", &x, &h);
			printf("Точки в которых данная функция меняет знак:\n");
			calculate(selected_func, x, h);
		}
		}
	} while (menu_choice != 5);
	return 0;
}

double Y(double x) {
	if (x > 0) return log(fabs(sqrt(x * x * x)));
}

double V(double x) {
	if (x > 1) return sqrt(tan(x * x - 1)); 
	else if (x >= 0 && x <= 1) return -2 * x;
	else return pow(E, cos(x));
}

double S(double x) {
	if (x == -1) {
		double a = x - 1;
		double b = x + 1;
		double c = a / b;
		return c + (1 / 3 * pow(c, 3) + (1 / 5 * pow(c, 5) + (1 / 7 * pow(c, 7))));
	} //при x = -1 происходит деление на ноль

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
	for (double x = xn; x <= xk; x += h) {
		printf("%lf | %lf\n", x, f(x));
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
void calculate(ptr_func f, double *x, int n) {
	for (x; x < 5; x += h) {
		if (f(x) * f(x - h) < 0.0) printf("%lf\n", x);
		else printf("");
	}
}