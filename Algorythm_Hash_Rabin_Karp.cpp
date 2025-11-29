#include <iostream>
#include <string>
#include <Windows.h>

#define _PRINT_S std::cout <<
#define _PRINT_E << std::endl
#define _UINPUT std::cin >>
#define _STR std::string

int calc_hash(_STR& str, uint64_t size, uint64_t pos = 0)
{
	uint64_t hash = 0;

/*	for (uint64_t i = pos; i < size; i++)
		hash += str[i] * (std::pow(29, i));

	return hash % 1000;*/

	for (char i = pos; i < size; i++)
		hash += static_cast<uint64_t>(str[i]);

	return hash;
}

int find_substring_light_rabin_karp(_STR& str, _STR& sub_str)
{
	if(sub_str.length() <= str.length())
	{
		uint64_t hash_sub_str = calc_hash(sub_str, sub_str.length()), hash_str = 0;

		for (int i = 0; i < str.length(); i++)
		{
			if (i == 0)
				hash_str = calc_hash(str, sub_str.length());
			else
			{
				if ((i + sub_str.length() - 1) > str.length())
					return -1;

//				hash_str -= calc_hash(str, sub_str.length(), i - 1);
//				hash_str += calc_hash(str, sub_str.length(), i + sub_str.length() - 1);
				hash_str -= static_cast<uint64_t>(str[i - 1]);
				hash_str += static_cast<uint64_t>(str[i + sub_str.length() - 1]);
			}

			if (hash_str == hash_sub_str)
			{
				for (int j = 0; j < sub_str.length(); j++)
				{
					if (str[i + j] != sub_str[j])
						return -1;
				}

				return i;
			}
		}
	}

    return -1;
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");

	_STR u_str, u_substr;

	_PRINT_S "Введите строку, в которой будет осуществляться поиск: ";
	_UINPUT u_str;

	do
	{
		_PRINT_S "Введите подстроку, которую нужно найти: ";
		_UINPUT u_substr;

		if(find_substring_light_rabin_karp(u_str, u_substr) != -1)
			_PRINT_S "Подстрока " << u_substr << " найдена по индексу " << find_substring_light_rabin_karp(u_str, u_substr) _PRINT_E;
		else
			_PRINT_S "Подстрока " << u_substr << " не найдена" _PRINT_E;

	} while (u_substr != "exit");
}
