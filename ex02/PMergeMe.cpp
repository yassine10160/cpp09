/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PMergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yafahfou <yafahfou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 13:25:57 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/22 13:25:57 by yafahfou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PMergeMe.hpp"
#include <cstdlib>
#include <cctype>
#include <cerrno>
#include <climits>
#include <sys/time.h>

PMergeMe::PMergeMe(): _input() {}

PMergeMe::PMergeMe(const PMergeMe &other): _input(other._input) {}

PMergeMe &PMergeMe::operator=(const PMergeMe &other)
{
	if (this != &other)
		this->_input = other._input;
	return (*this);
}

PMergeMe::~PMergeMe() {}

const char *PMergeMe::ParseErrorException::what() const throw()
{
	return ("Error");
}

void PMergeMe::parseArgs(int argc, char **argv)
{
	for (int i = 1; i < argc; ++i)
	{
		std::string token(argv[i]);
		size_t idx = 0;

		if (token.empty())
			throw PMergeMe::ParseErrorException();
		if (token[0] == '+')
			idx = 1;
		if (idx >= token.size())
			throw PMergeMe::ParseErrorException();
		for (size_t j = idx; j < token.size(); ++j)
		{
			if (!std::isdigit(static_cast<unsigned char>(token[j])))
				throw PMergeMe::ParseErrorException();
		}

		errno = 0;
		char *endptr = 0;
		long val = std::strtol(token.c_str(), &endptr, 10);
		if (errno == ERANGE || *endptr != '\0' || val <= 0 || val > INT_MAX)
			throw PMergeMe::ParseErrorException();
		_input.push_back(val);
	}
	if (_input.empty())
		throw PMergeMe::ParseErrorException();
}

std::vector<size_t> PMergeMe::jacobsthalOrder(size_t pendSize)
{
	std::vector<size_t> order;

	if (pendSize == 0)
		return (order);

	std::vector<size_t> jac;
	jac.push_back(0);
	jac.push_back(1);
	while (jac.back() < pendSize + 2)
	{
		size_t sz = jac.size();
		jac.push_back(jac[sz - 1] + 2 * jac[sz - 2]);
	}

	std::vector<bool> used(pendSize, false);
	size_t prev = 1;
	for (size_t k = 2; k < jac.size(); ++k)
	{
		size_t hi = jac[k];
		if (hi > pendSize + 1)
			hi = pendSize + 1;
		for (size_t i = hi; i > prev; --i)
		{
			if (i >= 2)
			{
				size_t pIdx = i - 2;
				if (pIdx < pendSize && !used[pIdx])
				{
					order.push_back(pIdx);
					used[pIdx] = true;
				}
			}
		}
		prev = jac[k];
		if (prev >= pendSize + 1)
			break;
	}

	for (size_t i = pendSize; i-- > 0; )
	{
		if (!used[i])
			order.push_back(i);
	}
	return (order);
}

void PMergeMe::sortVector(std::vector<long> &c)
{
	std::vector<long> vals(c.begin(), c.end());
	std::vector<size_t> allIdx(vals.size());
	for (size_t i = 0; i < vals.size(); ++i)
		allIdx[i] = i;

	std::vector<size_t> sortedIdx = sortIndices<std::vector<size_t> >(vals, allIdx);

	std::vector<long> result;
	result.reserve(vals.size());
	for (size_t i = 0; i < sortedIdx.size(); ++i)
		result.push_back(vals[sortedIdx[i]]);
	c = result;
}

void PMergeMe::sortDeque(std::deque<long> &c)
{
	std::vector<long> vals(c.begin(), c.end());
	std::vector<size_t> allIdx(vals.size());
	for (size_t i = 0; i < vals.size(); ++i)
		allIdx[i] = i;

	std::deque<size_t> sortedIdx = sortIndices<std::deque<size_t> >(vals, allIdx);

	std::deque<long> result;
	for (std::deque<size_t>::iterator it = sortedIdx.begin(); it != sortedIdx.end(); ++it)
		result.push_back(vals[*it]);
	c = result;
}

void PMergeMe::run(int argc, char **argv)
{
	if (argc < 2)
		throw PMergeMe::ParseErrorException();
	parseArgs(argc, argv);

	printSequence(_input, "Before: ");

	std::vector<long> vecData(_input.begin(), _input.end());
	std::deque<long> deqData(_input.begin(), _input.end());

	struct timeval t0;
	struct timeval t1;

	gettimeofday(&t0, NULL);
	sortVector(vecData);
	gettimeofday(&t1, NULL);
	double vecTime = (t1.tv_sec - t0.tv_sec) * 1e6 + (t1.tv_usec - t0.tv_usec);

	gettimeofday(&t0, NULL);
	sortDeque(deqData);
	gettimeofday(&t1, NULL);
	double deqTime = (t1.tv_sec - t0.tv_sec) * 1e6 + (t1.tv_usec - t0.tv_usec);

	printSequence(vecData, "After: ");

	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::deque  : " << deqTime << " us" << std::endl;
}
