/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dluis-ma <dluis-ma@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:31:19 by dluis-ma          #+#    #+#             */
/*   Updated: 2026/12/15 17:52:01 by dluis-ma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>

Server::Server(int port) : _serverFd(-1), _port(port) {
	
}

Server::~Server() {
	if (_serverFd != -1) {
		close(_serverFd);
	}
}

bool Server::createSocket() {
	_serverFd = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverFd == -1) {
		std::cerr << "Error creating socket" << std::endl;
		return false;
	}

	int opt = 1;
	if (setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
		std::cerr << "Error setting socket options" << std::endl;
		close(_serverFd);
		_serverFd = -1;
		return false;
	}
	
	std::cout << "Socket created successfully" << std::endl;

	struct sockaddr_in address = {};
	
	address.sin_family = AF_INET;
	address.sin_port = htons(_port);
	address.sin_addr.s_addr = INADDR_ANY;
	return true;
}