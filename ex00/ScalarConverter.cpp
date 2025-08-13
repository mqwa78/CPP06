/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 16:15:44 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/09 15:10:56 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ScalarConverter.hpp"

//	Constructors

ScalarConverter::ScalarConverter() {

	return;
}

ScalarConverter::ScalarConverter(ScalarConverter const & copy) {

	(void)copy;
	return;
}

ScalarConverter		&ScalarConverter::operator=(ScalarConverter const & other) {

	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter() {

	return;
}

//	Put	types

void	ScalarConverter::putChar(int c, bool isPossible) {
	
	if (!isPossible || c < CHAR_MIN || c > CHAR_MAX)
		std::cout << "char: impossible" << std::endl;
	else if (!std::isprint(c))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(c) << "'" << std::endl;
}

void	ScalarConverter::putInt(int i, bool isPossible) {

	if (!isPossible)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << i << std::endl;
}

void	ScalarConverter::putFloat(float f, bool isPossible, int flag) {
	if (!isPossible)
		std::cout << "float: impossible" << std::endl;
	else if (flag == 1)
		std::cout << "float: " << "nanf" << std::endl;
	else if (flag == 2)
		std::cout << "float: " << "inff" << std::endl;
	else if (flag == 3)
		std::cout << "float: " << "-inff" << std::endl;
	else
		std::cout << "float: " << std::setprecision(1) << std::fixed << f << "f" << std::endl;
}

void	ScalarConverter::putDouble(double d, bool isPossible, int flag) {
	if (!isPossible)
		std::cout << "double: impossible" << std::endl;
	else if (flag == 1)
		std::cout << "double: " << "nan" << std::endl;
	else if (flag == 2)
		std::cout << "double: " << "inf" << std::endl;
	else if (flag == 3)
		std::cout << "double: " << "-inf" << std::endl;
	else
		std::cout << "double: " << std::setprecision(1) << std::fixed << d << std::endl;
}

//	Convert types

static void	toChar(const std::string & str) {

	int c;

	c = str[0];
	ScalarConverter::putChar(c);
	ScalarConverter::putInt(c);
	ScalarConverter::putFloat(static_cast<float>(c), 1, 0);
	ScalarConverter::putDouble(static_cast<double>(c), 1, 0);
}

static void	toInt(const std::string & str) {

	long long	n;
	float		f;
	double		d;
	int			flag = 0;

	if (str.size() < 12) {
		n = atoll(str.c_str());
		if (n >= INT_MIN && n <= INT_MAX)
		{
			ScalarConverter::putChar(static_cast<int>(n));
			ScalarConverter::putInt(static_cast<int>(n));
			ScalarConverter::putFloat(static_cast<float>(n), 1, 0);
			ScalarConverter::putDouble(static_cast<double>(n), 1, 0);
		}
		else
		{
			ScalarConverter::putChar(0, false);
			ScalarConverter::putInt(0, false);
			ScalarConverter::putFloat(static_cast<float>(n), 1, 0);
			ScalarConverter::putDouble(static_cast<double>(n), 1, 0);
		}
	}
	else
	{
		ScalarConverter::putChar(0, false);
		ScalarConverter::putInt(0, false);
		d = atof(str.c_str());
		f = static_cast<float>(d);
		if (std::isnan(f))
			flag = 1;
		else if (std::isinf(f))
		{
			if (f > 0)
				flag = 2;
			else if (f < 0)
				flag = 3;
		}
		ScalarConverter::putFloat(f, 1, flag);
		flag = 0;
		if (std::isnan(d))
			flag = 1;
		else if (std::isinf(d))
		{
			if (d > 0)
				flag = 2;
			else if (d < 0)
				flag = 3;
		}
		ScalarConverter::putDouble(d, 1, flag);
	}
}

static void	toFloat(const std::string & str) {

	double	d;
	float	f;
	int		flag = 0;

	if (str == "nanf")
		flag = 1;
	else if (str == "inff")
		flag = 2;
	else if (str == "-inff")
		flag = 3;
	d = atof(str.c_str());
	f = static_cast<float>(d);
	if (d < INT_MIN || d > INT_MAX || flag == 1)
	{
		ScalarConverter::putChar(0, false);
		ScalarConverter::putInt(0, false);
	}
	else
	{
		ScalarConverter::putChar(static_cast<int>(d), true);
		ScalarConverter::putInt(static_cast<int>(d), true);
	}
	ScalarConverter::putFloat(f, 1, flag);
	ScalarConverter::putDouble(d, 1, flag);
}

static void	toDouble(const std::string & str) {

	double	d;
	float	f;
	int		flag = 0;

	if (str == "nan")
		flag = 1;
	else if (str == "inf")
		flag = 2;
	else if (str == "-inf")
		flag = 3;
	d = atof(str.c_str());
	f = static_cast<float>(d);
	if (d < INT_MIN || d > INT_MAX || flag == 1)
	{
		ScalarConverter::putChar(0, false);
		ScalarConverter::putInt(0, false);
	}
	else
	{
		ScalarConverter::putChar(static_cast<int>(d), true);
		ScalarConverter::putInt(static_cast<int>(d), true);
	}
	ScalarConverter::putFloat(f, 1, flag);
	ScalarConverter::putDouble(d, 1, flag);
}

//	Ckeck types

static bool	isChar(const std::string & str) {

	return (str.size() == 1 && !std::isdigit(static_cast<unsigned char>(str[0])));
}

static bool	isInt(const std::string & str) {

	int		index;

	if ((int)str.size() < 1)
		return (false);
	if (str[0] != '+' && str[0] != '-' && !std::isdigit(str[0]))
		return (false);
	if (str[0] == '+' || str[0] == '-')
		index = 1;
	else
		index = 0;
	if (index >= (int)str.size()) 
		return (false);
	while (index < (int)str.size())
	{
		if (!std::isdigit(str[index]))
			return (false);
		index++;
	}
	return (true);
}

static bool	isFloat(const std::string & str) {

	int		index;
	int		countDigits;
	int		dot;

	if (str.size() < 3)
		return (false);
	if (str == "inff" || str == "-inff" || str == "nanf")
		return (true);
	if (str[str.size() - 1] != 'f')
		return (false);
	dot = 0;
	countDigits = 0;
	index = 0;
	if (str[index] != '+' && str[index] != '-' && str[index] != '.' && !std::isdigit(str[index]))
		return (false);
	if (str[index] == '+' || str[index] == '-')
		index++;
	while (index < ((int)str.size() - 1))
	{
		if (!std::isdigit(str[index]) && str[index] != '.')
			return (false);
		if (str[index] == '.')
			dot++;
		else if (std::isdigit(str[index]))
			countDigits++;
		index++;
	}
	if (dot != 1 || countDigits == 0)
		return (false);
	return (true);
}

static bool	isDouble(const std::string & str) {

	int		index;
	int		countDigits;
	int		dot;

	if (str.size() < 2)
		return (false);
	if (str == "inf" || str == "-inf" || str == "nan")
		return (true);
	dot = 0;
	index = 0;
	countDigits = 0;
	if (str[index] != '+' && str[index] != '-' && str[index] != '.' && !std::isdigit(str[index]))
		return (false);
	if (str[index] == '+' || str[index] == '-')
		index++;
	while (index < ((int)str.size()))
	{
		if (!std::isdigit(str[index]) && str[index] != '.')
			return (false);
		if (str[index] == '.')
			dot++;
		else if (std::isdigit(str[index]))
			countDigits++;
		index++;
	}
	if (dot != 1 || !countDigits)
		return (false);
	return (true);
}

//	Member Functions

void	ScalarConverter::convert(const std::string & str) {

	if (isChar(str))
		toChar(str);
	else if (isInt(str))
		toInt(str);
	else if (isFloat(str))
		toFloat(str);
	else if (isDouble(str))
		toDouble(str);
	else
		throw WrongInput();
}

//	Exceptions

const char	*ScalarConverter::WrongInput::what() const throw() {

	return ("error: invalid input");
}
