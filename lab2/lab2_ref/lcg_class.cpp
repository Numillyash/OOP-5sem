#include "lcg_class.h"

// 1, 2, 3, 4

LCG_Class::LCG_Class(ull _a, ull _x0, ull _c, ull _m, FileOutput *_out) : a(_a), x0(_x0), c(_c), m(_m), out(_out) {}

ull LCG_Class::_euclide_algorithm(ull a, ull b)
{
	if (a < b)
	{
		ull temp = b;
		b = a;
		a = temp;
	}
	ull r = a % b;
	if (r != 0)
		return _euclide_algorithm(b, r);
	else
		return b;
}

ull LCG_Class::mul_mod(ull a, ull b, ull m)
{
	ull d = 0, _a = a, _b = b;
	int i_a = 0, i_b = 0, zn = 1;

	while (_a) // ������� ����� a
	{
		i_a++;
		_a >>= 1;
	}
	while (_b) // ������� ����� b
	{
		i_b++;
		_b >>= 1;
	}

	if (i_a + i_b <= 64)  // ���� ����� ����� �� ��������� 64
		return a * b % m; // ���������� ������� ����������

	// ����: a mod m = (a-m) mod m
	// ��� ��� �� ������ ������ ��������������� �����,
	// ����� ������� m-a � ���� ��� ������ ����
	// (-a) mod m = -(a mod m) = m - (a mod m) = m - a (a < m)
	//
	// (-a * b) mod m = (-a) mod m * b mod m = -(a mod m * b mod m) =
	// = -((a * b) mod m) = m - ((a * b) mod m)
	//
	// ((a * b) mod m) = m - (-a * b) mod m
	//
	// (-a * -b) mod m = (-a) mod m * (-b) mod m =
	// = (a mod m * b mod m) = (a * b) mod m
	//
	// (a * b) mod m = (-a * -b) mod m

	if (i_a > 32)
	{
		_a = m - a;
		zn *= -1;
	}
	else
		_a = a;
	if (i_b > 32)
	{
		_b = m - b;
		zn *= -1;
	}
	else
		_b = b;

	// ������� ��, ��� �������������� ������ � 64 ����
	d = _a * _b;

	d %= m;

	if (zn == -1) // ���� ����� ��������
		d = m - d;

	return d;
}

ull LCG_Class::sum_mod(ull a, ull b, ull m)
{
	ull d = 0, _a = a, _b = b;
	int i_a = 0, i_b = 0, zn = 0;

	while (_a) // ������� ����� a
	{
		i_a++;
		_a >>= 1;
	}
	while (_b) // ������� ����� b
	{
		i_b++;
		_b >>= 1;
	}

	if ((max(i_a, i_b)) <= 63) // ���� ����� ����� �� ��������� 64
		return (a + b) % m;	   // ���������� ������� ����������

	// ����: a mod m = (a-m) mod m
	// ��� ��� �� ������ ������ ��������������� �����,
	// ����� ������� m-a � ���� ��� ������ ����
	// (-a) mod m = -(a mod m) = m - (a mod m) = m - a (a < m)
	//
	// ���� �������� ��� �����
	// (a+b) mod m = m - (_a + _b) = m - (m - a + m - b) = (a + b - m) = (a+b) mod m
	//
	// ���� �������� a
	// (a+b) mod m = - _a + b = -(m - a) + b = a + b - m = (a+b) mod m
	// ���� _a > b (b - _a < 0)
	// - _a + b = -(_a - b) = m - (_a - b)
	//
	// ���� �������� b
	// (a+b) mod m = a - _b = a - (m - b) = a + b - m = (a+b) mod m
	// ���� _b > a (a - _b < 0)
	// a - _b = -(_b - a) = m - (_b - a)
	//

	if (i_a > 63)
	{
		_a = m - a;
		zn = 1;
	}
	else
		_a = a;
	if (i_b > 63)
	{
		_b = m - b;
		if (zn == 1)
			zn = 3;
		else
			zn = 2;
	}
	else
		_b = b;

	if (zn == 3)
	{
		d = m - (_a + _b);
	}
	if (zn == 2)
	{
		if (a - _b < 0)
			d = m - (_b - a);
		else
			d = a - _b;
	}
	if (zn == 1)
	{
		if (b - _a < 0)
			d = m - (_a - b);
		else
			d = b - _a;
	}
	if (zn == 0)
	{
		d = _a + _b;
	}
	return d;
}

ull LCG_Class::charToUll(char *str)
{
	ull res = 0, step = 1;
	for (int i = strlen(str) - 1; i >= 0; i--)
	{
		res += str[i] == '1' ? step : 0;
		step <<= 1;
	}
	return res;
}

ull LCG_Class::rand_get_next()
{
	ull next = sum_mod(mul_mod(a, x0, m), c, m);
	x0 = next;
	return next;
}

void LCG_Class::get_c_wm()
{
	ull _c, m = c, c_max = x0, c_min = a;
	ull count = 0;
	if (m == 0 || c_max == 0 || c_min == 0 || c_max < c_min || c_max >= m)
	{
		out->save_text("no solution");
	}
	else
	{
		for (_c = c_min; _c <= c_max; _c++)
		{
			if (_c >= m)
				break;
			if (_euclide_algorithm(m, _c) == 1)
			{
				count++;
				out->save_int(_c);
			}
		}
	}
	if (!count)
	{
		out->save_text("no solution");
	}
}

void LCG_Class::get_a_wm()
{
	ull _b = 1, _m, _a;
	ull i = 3;

	_m = a;

	if (_m % 2 == 0)
	{
		_b *= 2;
		_m /= 2;
		if (_m % 2 == 0)
		{
			_b *= 2;
			_m /= 2;
		}
		while (_m % 2 == 0)
			_m /= 2;
	}

	while (_m > 1)
	{
		if (_m % i == 0)
		{
			_b *= i;
			while (_m % i == 0)
				_m /= i;
		}
		i += 2;
	}
	_a = _b + 1;
	_m = a;
	printf("%d %d\n", _a, _m);
	if (_a > _m || _a == 0 || _m == 0)
	{
		out->save_text("no solution");
	}
	else
	{
		out->save_int(_a);
	}
}

void LCG_Class::lcg_wm(ull n)
{
	ull i;

	if (n == 0 || m == 0 || a < 2 || (x0 == 0 && c == 0) || a >= m || x0 >= m || c >= m)
	{
		out->save_text("no solution");
	}
	else
	{
		for (i = 0; i < n; i++)
		{
			out->save_bin(rand_get_next());
		}
	}
}

ull LCG_Class::getMean(char *inp_file)
{
	FILE *inp = fopen(inp_file, "r");
	if (inp == NULL)
	{
		out->save_text("no solution");
		exit(EXIT_SUCCESS);
	}

	ull count = 0, mean = 0, now;
	char bin_num[70];

	while (fgets(bin_num, 66, inp) != NULL)
	{
		char *backN = strchr(bin_num, '\n');
		if (backN != NULL)
			*backN = '\0';

		now = charToUll(bin_num);
		count++;

		mean = (ull)(((double)mean * (count - 1) + now) / count);
	}

	printf("\n");
	fclose(inp);
	return mean;
}

void LCG_Class::getCounts(char *inp_file, ull *serCount, ull *serLength, ull *length, ull mean)
{
	FILE *inp = fopen(inp_file, "r");
	if (inp == NULL)
	{
		out->save_text("no solution");
		exit(EXIT_SUCCESS);
	}

	ull count = 0, prev = 255, now_ull, now, len = 0;
	char bin_num[70];

	while (fgets(bin_num, 66, inp) != NULL)
	{
		char *backN = strchr(bin_num, '\n');
		if (backN != NULL)
			*backN = '\0';

		now_ull = charToUll(bin_num);

		now = now_ull > mean ? 1 : 0;

		if (now != prev)
		{
			(*serCount)++;
			if (len > *serLength)
				*serLength = len;
			len = 0;
		}
		else
		{
			len++;
		}
		prev = now;
		count++;
	}
	*length = count;
	printf("\n");
	fclose(inp);
}

void LCG_Class::test_wm(char *inp_file)
{
	ull serCount = 0, lenCount = 0, count, mean;

	mean = getMean(inp_file);
	getCounts(inp_file, &serCount, &lenCount, &count, mean);

	char b1, b2;
	double percent[6] = {0.10, 0.05, 0.025, 0.02, 0.01, 0.005};
	double koef[6] = {1.645, 1.96, 2.241, 2.326, 2.576, 2.807};

#define NUMB 1

	b1 = lenCount < (ull)(3.3 * (log((double)count) + 1)) ? 1 : 0;
	b2 = serCount > (ull)(0.5 * (count + 1 - koef[NUMB] * sqrt((double)count - 1))) ? 1 : 0;

	if (b1 & b2)
		printf("for a = %f and k = %f alls good", percent[NUMB], koef[NUMB]);
	else
		printf("for a = %f and k = %f alls bad", percent[NUMB], koef[NUMB]);
}
