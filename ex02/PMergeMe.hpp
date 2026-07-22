/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PMergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yafahfou <yafahfou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/22 13:25:57 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/22 13:25:57 by yafahfou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <exception>

class PMergeMe
{
	public:
		PMergeMe();
		PMergeMe(const PMergeMe &other);
		PMergeMe &operator=(const PMergeMe &other);
		~PMergeMe();

		void run(int argc, char **argv);

		class ParseErrorException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};

	private:
		std::vector<long> _input;

		void parseArgs(int argc, char **argv);
		void sortVector(std::vector<long> &c);
		void sortDeque(std::deque<long> &c);

		static std::vector<size_t> jacobsthalOrder(size_t pendSize);

		template <typename Container>
		static void printSequence(const Container &c, const std::string &label)
		{
			std::cout << label;
			for (typename Container::const_iterator it = c.begin(); it != c.end(); ++it)
				std::cout << *it << " ";
			std::cout << std::endl;
		}

		template <typename IdxContainer>
		static size_t findBoundPos(const IdxContainer &chain, size_t targetOrigIdx)
		{
			for (size_t i = 0; i < chain.size(); ++i)
			{
				if (chain[i] == targetOrigIdx)
					return i;
			}
			return chain.size();
		}

		template <typename IdxContainer>
		static void binaryInsertIndex(IdxContainer &chain, size_t bound, const std::vector<long> &vals, size_t elemIdx)
		{
			size_t lo = 0;
			size_t hi = bound;
			while (lo < hi)
			{
				size_t mid = lo + (hi - lo) / 2;
				if (vals[chain[mid]] < vals[elemIdx])
					lo = mid + 1;
				else
					hi = mid;
			}
			chain.insert(chain.begin() + lo, elemIdx);
		}

		/*
		** Recursively sorts `indices` (positions into `vals`) using the
		** Ford-Johnson merge-insertion algorithm, returning the indices in
		** ascending order of their value. `IdxContainer` is either
		** std::vector<size_t> or std::deque<size_t>, so the real insertion
		** work happens on the container being benchmarked.
		*/
		template <typename IdxContainer>
		static IdxContainer sortIndices(const std::vector<long> &vals, const std::vector<size_t> &indices)
		{
			IdxContainer chain;
			size_t n = indices.size();

			if (n == 0)
				return chain;
			if (n == 1)
			{
				chain.push_back(indices[0]);
				return chain;
			}

			bool hasStraggler = (n % 2 == 1);
			size_t stragglerIdx = hasStraggler ? indices[n - 1] : 0;
			size_t m = hasStraggler ? n - 1 : n;
			size_t k = m / 2;

			std::vector<size_t> biggerIdx(k);
			std::vector<size_t> smallerIdx(k);
			for (size_t i = 0; i < k; ++i)
			{
				size_t i1 = indices[2 * i];
				size_t i2 = indices[2 * i + 1];
				if (vals[i1] > vals[i2])
				{
					biggerIdx[i] = i1;
					smallerIdx[i] = i2;
				}
				else
				{
					biggerIdx[i] = i2;
					smallerIdx[i] = i1;
				}
			}

			IdxContainer sortedBigger = sortIndices<IdxContainer>(vals, biggerIdx);

			std::vector<size_t> sortedBiggerVec(k);
			size_t pos = 0;
			for (typename IdxContainer::iterator it = sortedBigger.begin(); it != sortedBigger.end(); ++it, ++pos)
				sortedBiggerVec[pos] = *it;

			std::vector<size_t> posOf(vals.size());
			for (size_t i = 0; i < k; ++i)
				posOf[biggerIdx[i]] = i;

			chain.push_back(smallerIdx[posOf[sortedBiggerVec[0]]]);
			for (size_t j = 0; j < k; ++j)
				chain.push_back(sortedBiggerVec[j]);

			std::vector<size_t> pend;
			for (size_t j = 1; j < k; ++j)
				pend.push_back(smallerIdx[posOf[sortedBiggerVec[j]]]);

			std::vector<size_t> order = jacobsthalOrder(pend.size());

			for (size_t oi = 0; oi < order.size(); ++oi)
			{
				size_t t = order[oi];
				size_t elemIdx = pend[t];
				size_t boundOrigIdx = sortedBiggerVec[t + 1];
				size_t bound = findBoundPos<IdxContainer>(chain, boundOrigIdx);
				binaryInsertIndex<IdxContainer>(chain, bound, vals, elemIdx);
			}

			if (hasStraggler)
				binaryInsertIndex<IdxContainer>(chain, chain.size(), vals, stragglerIdx);

			return chain;
		}
};

#endif
