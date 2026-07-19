/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rpn.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yassinefahfouhi <yassinefahfouhi@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 16:01:48 by yassinefahf       #+#    #+#             */
/*   Updated: 2026/07/19 16:40:28 by yassinefahf      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <iostream>
#include <sstream>

class Rpn
{
	private:
		std::stack<int> _s;
	public:
		Rpn();
		Rpn(char *line);
		Rpn(const Rpn &other);
		Rpn &operator=(const Rpn &other);
		~Rpn();

		class ParseErrorException : public std::exception
		{
			private:
				std::string _message;
			public:
				ParseErrorException(std::string message): _message(message) {};
				virtual ~ParseErrorException() throw () {};
				const char *what() throw() {return _message.c_str();};
		}
};

#endif