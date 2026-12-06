#include<iostream>
#include<sys/socket.h>
#include<netdb.h>
#include<netinet/in.h>
#include<unistd.h>
#include<cstring>
#include<string>

int main(){
    struct addrinfo hints, *res;
    int status;

    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if( (status = getaddrinfo(NULL, "3000", &hints, &res)) != 0){
        std::cout<<"getaddrinfo() failed with: "<<status;
        return 1;
    }

    int sockfd = socket(res->ai_family, res->ai_socktype, 0);
    if(sockfd == -1){
        std::cout<<"socket() failed with -1";
        return 1;
    }
    int yes = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    status = bind(sockfd, res->ai_addr, res->ai_addrlen);
    if(status == -1){
        std::cout<<"bind() failed with -1";
        return 1;
    }

    freeaddrinfo(res);

    int backlog = 5;
    status = listen(sockfd, backlog);
    if(status == -1){
        std::cout<<"listen() failed with -1";
        return 1;
    }
    std::cout<<"Listening on port 3000\n";

    struct sockaddr_storage connector_addr;
    unsigned int size = sizeof(connector_addr);

    int new_sockfd = accept(sockfd, (struct sockaddr*)&connector_addr, &size);
    if(new_sockfd == -1){
        std::cout<<"accept() failed with -1";
        return 1;
    }

    std::string msg_data = "<!doctype html>\n<html>\n<head>"
    "\n<link rel=\"stylesheet\" href=\"styles.css\">"
    "\n\t<title>im blue</title>\n</head>"
    "\n\t<body>\n\t\t<h1>I'M BLUE</h1>\n\t</body>\n</html>";
    std::cout<<"length of msg_data: "<<msg_data.size()<<"\n";
    std::string msg_header = "HTTP/1.0 200 OK\r\n" 
    "Date: Sat, 05 Dec 2026 12:00:00 GMT\r\n" 
    "Server: Kevin's server\r\n" 
    "Last-Modified: Sat, 05 Dec 2026 12:00:00 GMT\r\n" 
    "Content-Type: text/html\r\n" 
    "Content-Length: "+std::to_string(msg_data.size())+ 
    "\r\n\r\n"; // add a line with CRLF before the Entity-Body. \r is CR and \n is LF 
    std::string msg = msg_header + msg_data;
    std::cout<<"msg: *********************\n"<<msg<<"\n*********************\n";


    std::string msg2_data = "body { background-color: blue; }";
    std::string msg2_header = "HTTP/1.0 200 OK\r\n" 
    "Date: Sat, 05 Dec 2026 12:00:00 GMT\r\n" 
    "Server: Kevin's server\r\n" 
    "Last-Modified: Fri, 01 Aug 2003 12:45:26 GMT\r\n" 
    "Content-Type: text/css\r\n" 
    "Content-Length: "+std::to_string(msg2_data.size())+ 
    "\r\n\r\n";
    std::string msg2 = msg2_header + msg2_data;


    std::cout<<"length of msg_data: "<<msg_data.size()<<"\n";
    unsigned int length = msg.size();

    int bytes_sent = send(new_sockfd, msg.c_str(), length, 0);
    if(bytes_sent == -1){
        std::cout<<"send() failed\n";
        return 1;
    }
    std::cout<<"bytes sent: "<<bytes_sent<<"\n";

    std::cout<<"calling recv()...\n\n";
    char my_buffer[1000]{};
    int bytes_read = recv(new_sockfd, my_buffer, sizeof(my_buffer), 0);
    if(bytes_read == -1){
        std::cout<<"recv() failed with -1\n";
        return 1;
    }
    else if(bytes_read == 0){
        std::cout<<"recv() returned 0, meaning connection closed on remote side";
        return 1;
    }
    std::cout<<"bytes read: "<<bytes_read<<"\n\n**********************\n";
    my_buffer[bytes_read] = '\0'; // manual null termination, since recv() doesn't do this
    std::cout<<my_buffer<<"\n"; 
    
    int css_sockfd = accept(sockfd, (struct sockaddr*)&connector_addr, &size);
    if(css_sockfd == -1){
        std::cout<<"accept()2 failed with -1\n";
        return 1;
    }
    std::cout<<"length of msg2_data: "<<msg_data.size()<<"\n";
    length = msg2.size();
    bytes_sent = send(css_sockfd, msg2.c_str(), length, 0);
    if(bytes_sent == -1){
        std::cout<<"second send() failed\n";
        return 1;
    }
    std::cout<<"A second send() has hit the towers.\n";
    std::cout<<"bytes sent: "<<bytes_sent<<"\n";

    memset(&my_buffer, 0, bytes_read);
    bytes_read = recv(css_sockfd, my_buffer, sizeof(my_buffer), 0);
    if(bytes_read == -1){
        std::cout<<"recv()2 failed with -1\n";
        return 1;
    }
    else if(bytes_read == 0){
        std::cout<<"recv()2 returned 0, meaning connection closed on remote side";
        return 1;
    }
    std::cout<<"(2nd recv) )bytes read: "<<bytes_read<<"\n\n**********************\n";
    my_buffer[bytes_read] = '\0'; // manual null termination, since recv() doesn't do this
    std::cout<<my_buffer<<"\n"; 


    int css_sockfd2 = accept(sockfd, (struct sockaddr*)&connector_addr, &size);
    if(css_sockfd2 == -1){
        std::cout<<"accept()3 failed with -1\n";
        return 1;
    }
    bytes_sent = send(css_sockfd2, msg2.c_str(), length, 0);
    if(bytes_sent == -1){
        std::cout<<"third send() failed\n";
        return 1;
    }
    std::cout<<"A third send() has hit the towers.\n";
    std::cout<<"bytes sent: "<<bytes_sent<<"\n";

    memset(&my_buffer, 0, bytes_read);
    bytes_read = recv(css_sockfd2, my_buffer, sizeof(my_buffer), 0);
    if(bytes_read == -1){
        std::cout<<"recv()3 failed with -1\n";
        return 1;
    }
    else if(bytes_read == 0){
        std::cout<<"recv()3 returned 0, meaning connection closed on remote side";
        return 1;
    }
    std::cout<<"(3rd recv) )bytes read: "<<bytes_read<<"\n\n**********************\n";
    my_buffer[bytes_read] = '\0'; // manual null termination, since recv() doesn't do this
    std::cout<<my_buffer<<"\n";

    close(new_sockfd); // since we're not expecting more connections
    close(css_sockfd);
    close(css_sockfd2);
    close(sockfd);
}