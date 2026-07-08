/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yafahfou <yafahfou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 13:48:38 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/08 18:19:50 by yafahfou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(): _data() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other): _data(other._data){}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
    {
        this->_data = other._data;
    }
    return (*this);
}

BitcoinExchange::~BitcoinExchange(){}

void BitcoinExchange::exchange(const std::string &date, double amount)
{
    (void)date;
    (void)amount;
    this->parseData("data.csv");
}
void BitcoinExchange::parseData(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    std::string line;
    std::string date;
    std::string value;

    if (!file)
    {
        std::cerr<<"Error: could not open file"<<std::endl;
    }
    while (std::getline(file, line))
    {
        std::size_t pos = line.find(',');
        if (pos != std::string::npos)
        {
            date = line.substr(0, pos);
            std::cout<<"date: "<<date<<std::endl;
            std::cout<<"value: "<<value<<std::endl;
            value = line.substr(pos + 1);
            int v = std::atoi(value.c_str());
            this->_data.insert(std::make_pair(date, v));
        }    
    }
    
}