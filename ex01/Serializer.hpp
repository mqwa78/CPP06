/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 18:32:29 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/10 21:41:31 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERIALIZER_HPP
# define SERIALIZER_HPP

# include <stdint.h>
# include <string>

struct Data
{
	std::string s1;
	std::string s2;
	int n;
};

class Serializer
{
	public:
			static uintptr_t	serialize(Data *ptr);
			static Data			*deserialize(uintptr_t raw);

	private:
			Serializer();
			Serializer(Serializer const & copy);
			Serializer	&operator=(Serializer const & other);
			~Serializer();
};

#endif