/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yassinefahfouhi <yassinefahfouhi@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 18:08:03 by yafahfou          #+#    #+#             */
/*   Updated: 2026/07/13 14:54:47 by yassinefahf      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int ac, char **av)
{
    if (ac == 2)
    {
        try
        {
            BitcoinExchange test(av[1]);
        }
        catch (const std::exception &e)
        {
            std::cout<<e.what();
        }
    }
    else
        std::cout<<"Error: Not Enough Arguments"<<std::endl;
}