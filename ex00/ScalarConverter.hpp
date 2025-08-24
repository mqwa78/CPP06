/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 15:08:12 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/24 20:19:51 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <string>
# include <iostream>
# include <exception>
# include <sstream>
# include <climits>
# include <limits>
# include <cfloat>
# include <cctype>
# include <cmath>
# include <math.h>
# include <iomanip>
# include <cerrno>

class ScalarConverter
{
		public:
					static void	convert(const std::string & str);

		//	Display functions
					static void	putChar(int c, bool isPossible = true);
					static void	putInt(int n, bool isPossible = true);
					static void	putDouble(double d, bool isPossible, int flag);
					static void	putFloat(float f, bool isPossible, int flag);

		//	Exceptions
		class WrongInput : public std::exception
		{
					public:
							virtual char const	*what(void) const throw();
		};

		//	private constructors because its a static class
		private:
					ScalarConverter();
					ScalarConverter(ScalarConverter const & copy);
					ScalarConverter		&operator=(ScalarConverter const & other);
					~ScalarConverter();
};

#endif