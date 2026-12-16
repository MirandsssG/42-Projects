/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dluis-ma <dluis-ma@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:31:19 by dluis-ma          #+#    #+#             */
/*   Updated: 2026/12/16 19:12:56 by dluis-ma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Server.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>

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
	

	struct sockaddr_in address = {};
	
	address.sin_family = AF_INET;
	address.sin_port = htons(_port);
	address.sin_addr.s_addr = INADDR_ANY;

	if (bind(_serverFd, (struct sockaddr*)&address, sizeof(address)) == -1) {
		std::cerr << "Error binding socket" << std::endl;
		close(_serverFd);
		_serverFd = -1;
		return false;
	}
	
	if (!setNonBlocking(_serverFd)) {
		close(_serverFd);
		_serverFd = -1;
		return false;
	}
	
	std::cout << "Socket created and configured successfully" << std::endl;

	return true;
}

bool Server::startListening() {
	if (listen(_serverFd, SOMAXCONN) == -1) {
		std::cerr << "Error listening on socket" << std::endl;
		close(_serverFd);
		_serverFd = -1;
		return false;
	}
	
	std::cout << "Server is listening on port " << _port << std::endl;
	return true;
}

bool Server::acceptClient() {
	struct sockaddr_in clientAddress = {};
	socklen_t clientAddressLen = sizeof(clientAddress);
	int clientFd = accept(_serverFd, (struct sockaddr*)&clientAddress, &clientAddressLen);
	if (clientFd == -1) {
		std::cerr << "Error accepting client connection" << std::endl;
		return false;
	}
	std::cout << "Accepted connection from " << inet_ntoa(clientAddress.sin_addr) << ":" << ntohs(clientAddress.sin_port) << std::endl;
	
	if (!setNonBlocking(clientFd)) {
		close(clientFd);
		return false;
	}
	close(clientFd);
	return true;
}

bool Server::setNonBlocking(int fd) {
	if (fcntl(fd, F_SETFL, O_NONBLOCK) == -1) {
		std::cerr << "Error setting to non-blocking mode" << std::endl;
		return false;
	}
	return true;
}

bool Server::waitForConnection() {
	struct pollfd pfd;
	
	pfd.fd = _serverFd;
	pfd.events = POLLIN;
	pfd.revents = 0;

	int result = poll(&pfd, 1, -1);

	if (result == -1) {
		std::cerr << "Error during poll" << std::endl;
		return false;
	}

	if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
		std::cerr << "Poll error on server socket" << std::endl;
		return false;
	}

	if (pfd.revents & POLLIN) {
		std::cout << "Incoming connection detected" << std::endl;
		return acceptClient();
	}

	return true;
}