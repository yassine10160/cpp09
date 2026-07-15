/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yassinefahfouhi <yassinefahfouhi@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/29 11:59:05 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/15 13:10:00 by yassinefahf      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <cstdlib>

class BitcoinExchange
{
    public:
        BitcoinExchange();
        BitcoinExchange(char *filename);
        ~BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &other);
        void    exchange(const std::string& date, double amount);
        static bool isValidDate(std::string date);
        static bool isValidAmount(std::string date);

        class FileErrorException : public std::exception
        {
            private:
                std::string _message;
            public:
                FileErrorException(std::string message): _message(message) {};
                virtual ~FileErrorException() throw() {};
                const char *what() const throw() { return _message.c_str();};
        };
    private:
        void    parseData(const std::string& filename);
        void    parseInputFile(char *filename);
        double  getBitcoinValue(const std::string& date);
        std::map<const std::string, float> _data;
        
};

#endif