/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:13:57 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/10 21:55:34 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include "Serializer.hpp"

void	printData(Data *data)
{
	std::cout << "string 1 : " << data->s1 << std::endl;
	std::cout << "string 2 : " << data->s2 << std::endl;
	std::cout << "n : " << data->n << std::endl;
}

int		main(void)
{
	Data	data;
	data.s1 = "Hello";
	data.s2 = "World !";
	data.n = 42;
	std::cout << "display data ...." << std::endl;
	printData(&data);
	std:: cout << std::endl;

	Data	*data2 = new Data();
	data2->s1 = "I love";
	data2->s2 = "carrots !";
	data2->n = -42;
	std::cout << "display data2 ...." << std::endl;
	printData(data2);
	std::cout << "Original pointer:    " << &data << std::endl;
	std::cout << "Deserialized pointer:" << data2 << std::endl;
	std:: cout << std::endl;

	std::cout << "Serialize process ....\n" << std::endl;
	uintptr_t	raw = Serializer::serialize(&data);
	delete data2;
	data2 = Serializer::deserialize(raw);
	std::cout << "display data ...." << std::endl;
	printData(&data);
	std:: cout << std::endl;
	std::cout << "display data2 ...." << std::endl;
	printData(data2);
	std::cout << "Original pointer:    " << &data << std::endl;
	std::cout << "Deserialized pointer:" << data2 << std::endl;

	return (0);
}