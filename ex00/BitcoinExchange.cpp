/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yassinefahfouhi <yassinefahfouhi@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 13:48:38 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/15 13:15:12 by yassinefahf      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(): _data() {}

BitcoinExchange::BitcoinExchange(char *filename)
{
    this->parseInputFile(filename);
    this->parseData("data.csv");
}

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

// bool BitcoinExchange::isValidDate(std::string &date)
// {}

void BitcoinExchange::parseInputFile(char *filename)
{
    std::string line;
    std::ifstream file(filename);

    if (!file)
    {
        throw BitcoinExchange::FileErrorException("Could Not Open Input File");
    }
    std::getline(file, line);
    if (line != "date | value")
        throw BitcoinExchange::FileErrorException("Error in parsing Input File");
    while (std::getline(file, line))
    {
        std::size_t pos = line.find('|');
        if (pos == std::string::npos)
            std::cout<<"Error: bad input"<<std::endl;
        else
        {
            std::string date = line.substr(0, pos);
            std::string amount = line.substr(pos + 1);
            if (isValidDate(date) && isValidAmount(amount))
                exchange(date, std::atof(amount.c_str()));
        }
    }

}

bool BitcoinExchange::isValidDate(std::string date)
{
    std::size_t pos = date.find('-');
    if (pos != std::string::npos)
    {
        int year = std::atoi(date.substr(0, pos).c_str());
        std::cout<<"year: "<<year<<std::endl;
    }
    else
    {
        std::cout<<"Error: bad input"<<std::endl;
        return false;
    }
    return true;
}
void BitcoinExchange::parseData(const std::string &filename)
{
    std::ifstream file(filename.c_str());
    std::string line;
    std::string date;
    std::string value;

    if (!file)
    {
        throw (BitcoinExchange::FileErrorException("Could Not Open Data File"));
        // std::cerr<<"Error: could not open file"<<std::endl;
    }
    while (std::getline(file, line))
    {
        std::size_t pos = line.find(',');
        if (pos != std::string::npos)
        {
            date = line.substr(0, pos);
            // std::cout<<"date: "<<date<<std::endl;
            // std::cout<<"value: "<<value<<std::endl;
            value = line.substr(pos + 1);
            float v = std::atof(value.c_str());
            this->_data.insert(std::make_pair(date, v));
        }    
    }
    // std::cout<<"check: "<<this->_data["2011-10-02"]<<std::endl;
}
