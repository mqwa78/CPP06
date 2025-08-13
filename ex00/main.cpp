/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 16:08:05 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/09 14:43:23 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ScalarConverter.hpp"

int		main(int ac, char **av)
{
	if (ac != 2) {
		std::cerr << "Usage: ./convert <char|int|float|double>" << std::endl;
		return (1);
	}
	try
	{
		ScalarConverter::convert(av[1]);
	}
	catch(const std::exception& e)
	{
		ScalarConverter::putChar(0, false);
    	ScalarConverter::putInt(0, false);
    	ScalarConverter::putFloat(0.0f, false, 0);
    	ScalarConverter::putDouble(0.0, false, 1);
	}
	return (0);
}
