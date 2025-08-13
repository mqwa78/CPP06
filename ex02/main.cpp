/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mqwa <mqwa@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 23:53:12 by mqwa              #+#    #+#             */
/*   Updated: 2025/08/12 15:20:51 by mqwa             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Base.hpp"
# include <ctime>

// rappel : srand/rand
// rand a besoin d'une seed généré par srand (definit pas time)
// sans srand (seed) rand sera probalement toujours egale 1

class D : public Base {};

static Base* generate(void)
{
    switch (rand() % 3)
    {
        case 0:
            return new A();
        case 1:
            return new B();
        case 2:
            return new C();
        default:
            std::cerr << "Error with the random generator" << std::endl;
            return (NULL);
    }
}

static void identify(Base *base)
{
	if (dynamic_cast<A *>(base))
		std::cout << "A is the identified type" << std::endl;
	else if (dynamic_cast<B *>(base))
		std::cout << "B is the identified type" << std::endl;
	else if (dynamic_cast<C *>(base))
		std::cout << "C is the identified type" << std::endl;
	else
		std::cout << "unknown type" << std::endl;
}

// meilleur approche en c++ "moderne"

/*static void identify(Base &base) {
	
	if (dynamic_cast<A *>(&base))
		std::cout << "A is the identified type" << std::endl;
	else if (dynamic_cast<B *>(&base))
		std::cout << "B is the identified type" << std::endl;
	else if (dynamic_cast<C *>(&base))
		std::cout << "C is the identified type" << std::endl;
	else
		std::cout << "unknown type" << std::endl;
}*/

static void identify(Base &p) {

	try {
		(void)dynamic_cast<A &>(p);
		std::cout << "A is the identified type" << std::endl;
		return;
	} catch (std::exception &e) {}

	try {
		(void)dynamic_cast<B &>(p);
		std::cout << "B is the identified type" << std::endl;
		return;
	} catch (std::exception &e) {}

	try {
		(void)dynamic_cast<C &>(p);
		std::cout << "C is the identified type" << std::endl;
		return;
	} catch (std::exception &e) {}

	std::cout << "unknown type" << std::endl;
}

int		main(void)
{
	std::srand(std::time(NULL));

	std::cout << "Test with valid class: " << std::endl;
	Base	*base = generate();
	identify(base);		// Identify the type of the instance (with a pointer).
	identify(*base);	// Identify the type of the instance (with a reference).
	delete(base);

	std::cout << std::endl;
	std::cout << "Test with unvalid class: " << std::endl;
	D	*wrong = new D();
	identify(wrong);
	identify(*wrong);
	delete(wrong);

	// ref = constante, ne peut pas etre egale a NULL.

	std::cout << std::endl;
	std::cout << "Test with NULL: " << std::endl;
	Base	*empty = NULL;
	identify(empty);

	//identify(*empty); Comportement indefini, probable segfault.

	return (0);
}
