/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Rpn.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yassinefahfouhi <yassinefahfouhi@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 16:07:36 by yassinefahf       #+#    #+#             */
/*   Updated: 2026/07/19 16:50:47 by yassinefahf      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Rpn.hpp"

Rpn::Rpn(): _s(){}

Rpn::Rpn(const Rpn &other): _s(other._s){}

Rpn::Rpn(char *line)
{
	std::istringstream iss(line);

	//parse the argument bro
}

Rpn &Rpn::operator=(const Rpn &other)
{
	if (this != &other)
	{
		this->_s = other._s;
	}
	return (*this);
}

Rpn::~Rpn() {}

