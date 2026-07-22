/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Rpn.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yafahfou <yafahfou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 16:07:36 by yassinefahf       #+#    #+#             */
/*   Updated: 2026/07/20 14:04:20 by yafahfou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Rpn.hpp"

Rpn::Rpn(): _s(){}

Rpn::Rpn(const Rpn &other): _s(other._s){}

Rpn::Rpn(char *line)
{

	if (!isValidInput(line))
		throw Rpn::ParseErrorException("Error");
}

bool Rpn::isValidInput(const std::string &input)
{
	//check if the input is valid
	//return true if valid, false otherwise
	std::istringstream iss(input);
	std::string token;

	while (iss >> token)
	{
		if (token.size() != 1 || (!isdigit(token[0]) && token[0] != '+' && token[0] != '-' && token[0] != '*' && token[0] != '/'))
		{
			return false;
		}
		if (isdigit(token[0]))
		{
			int num = token[0] - '0';
			if (num < 0 || num > 9)
				return false;
			_s.push(num);
		}
		else
		{
			if (_s.size() < 2)
				return false;
			int b = _s.top();
			_s.pop();
			int a = _s.top();
			_s.pop();
			switch (token[0])
			{
				case '+':
					_s.push(a + b);
					break;
				case '-':
					_s.push(a - b);
					break;
				case '*':
					_s.push(a * b);
					break;
				case '/':
					if (b == 0)
						return false;
					_s.push(a / b);
					break;
				default:
					return false;
			}
		}

	}
	std::cout << _s.top() << std::endl;
	return true;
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

