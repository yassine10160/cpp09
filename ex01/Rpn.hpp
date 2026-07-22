/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Rpn.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yafahfou <yafahfou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 16:01:48 by yassinefahf       #+#    #+#             */
/*   Updated: 2026/07/20 14:01:17 by yafahfou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <sstream>
#include <stack>

class Rpn
{
	private:
		std::stack<int> _s;
	public:
		Rpn();
		Rpn(char *line);
		Rpn(const Rpn &other);
		Rpn &operator=(const Rpn &other);
		bool isValidInput(const std::string &input);
		~Rpn();

		class ParseErrorException : public std::exception
		{
			private:
				std::string _message;
			public:
				ParseErrorException(std::string message): _message(message) {};
				virtual ~ParseErrorException() throw () {};
				const char *what() const throw() {return _message.c_str();};
		};
};

#endif