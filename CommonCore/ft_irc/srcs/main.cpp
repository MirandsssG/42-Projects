/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dluis-ma <dluis-ma@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:06:42 by dluis-ma          #+#    #+#             */
/*   Updated: 2026/12/16 19:12:33 by dluis-ma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Server.hpp"

int main()
{
	Server server (6667);

	if (!server.createSocket())
		return 1;
	if (!server.startListening())
		return 1;
	
	while (true) {
		if (!server.waitForConnection())
			return 1;
	}
}