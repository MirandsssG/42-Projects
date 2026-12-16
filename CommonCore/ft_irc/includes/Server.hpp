/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dluis-ma <dluis-ma@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 10:33:59 by dluis-ma          #+#    #+#             */
/*   Updated: 2026/12/16 19:03:00 by dluis-ma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

class Server {
	private:
		int _serverFd;
		int _port;
	public:
		Server(int port);
		~Server();
		
		bool createSocket();
		bool startListening();
		bool acceptClient();
		bool setNonBlocking(int fd);
		bool waitForConnection();
};

#endif