/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 18:38:51 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/09 18:48:53 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Serializer.hpp"

//	Constructors

Serializer::Serializer() {
	return;
}

Serializer::Serializer (Serializer const & copy) {
	(void)copy;
	return ;
}

Serializer::~Serializer() {
	return;
}

Serializer	&Serializer::operator=(Serializer const & other) {
	(void)other;
	return (*this);
}

//	Member functions

uintptr_t 	Serializer::serialize(Data* ptr) {
    return reinterpret_cast<uintptr_t>(ptr);
}

Data* 		Serializer::deserialize(uintptr_t raw) {
    return reinterpret_cast<Data*>(raw);
}
