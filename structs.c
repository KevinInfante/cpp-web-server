
/**
 * This page is for showing structs relevant to the posix socket programming api. 
 * (This file isn't meant to be compiled)
 */
#include<stdint.h> //for uint32_t

// "ai" is for "address info"
// "ai_family" is used to specify IPv4 or IPv6, or unspecified
struct addrinfo {
    int             ai_flags;       //AI_PASSIVE, AI_CANONNAME, etc.
    int             ai_family;      //AF_INET, AF_INET6, AF_UNSPEC //"AF" is for address family
    int             ai_socktype;    //SOCK_STREAM, SOCK_DGRAM
    int             ai_protocol;    //use 0 for "any"
    size_t          ai_addrlen;     //size of ai_addr in bytes
    struct sockadder *ai_addr;      //struct sock_addr_in or _in6
    char            *ai_canonname;  // full canonical hostname

    struct addrinfo *ai_next;       //linked list, next node
};

//struct sockaddr holds socket address information for many types of sockets
  // judging from later use, it is common to take a sockaddr_in or sockaddr_in6 var and cast it to (sockaddr *) when passing it to a fnc
struct sockaddr{
    unsigned int short  sa_family;  //address family, AF_xxx
    char                sa_data[14]; //14 bytes of protocol address
};
// sa_data contains a destination address and port number for the socket.

// (IPv4 only--see struct sockaddr_in6 for IPv6)
// _in is for "internet"
struct sockaddr_in {
    short int           sin_family;  //Address family, AF_INET for ipv4
    unsigned short int  sin_port;    // Port number // must be in network byte order
    struct in_addr      sin_addr;    // Internet address
    unsigned char       sin_zero[8]; //Same size as struct sockaddr
};

// Internet address (a structure for historical reason)
struct in_addr{
    uint32_t s_addr;            // that's a 32 bit integer (4 bytes)
};

//similar structs exist for ipv6
struct sockaddr_in6{
    uint16_t          sin6_family;   //Adress family, AF_INET6
    uint16_t          sin6_port;     //port, network byte order
    uint16_t          sin6_flowinfo; //ipv6 information
    struct in6_addr   sin6_addr;     //ipv6 address
    uint16_t          sin6_scope_id; //scope id
};

struct in6_addr{
    unsigned char   s6_addr[16];    //ipv6 address
};


// designed to be large enough to hold both ipv4 and ipv6 addresses
struct sockaddr_storage {
    sa_family_t     ss_family;  //address family, can be AF_INET or AF_INET6

    // all this is padding, implementation specific
    char           __ss_pad1[_SS_PADSIZE1];
    int64_t           __ss_align;
    char           __ss_pad2[_SS_PADSIZE2];
};





/*******EXAMPLE*****/
// converting string ip addresses to their binary representations
struct sockaddr_in sa;   // IPv4
struct sockaddr_in6 sa6; // IPv6

// pton means "presentation to network" converts address in ipv4(or 6) notation to struct in_addr or in6_addr
inet_pton(AF_INET, "10.12.110.57", &(sa.sin_addr));
inet_pton(AF_INET6, "2001:db8:63b3:1::3490", &(sa6.sin6_addr));

// now the reverse operation: inet_ntop "network to presentation"
// IPv4:
char ip4[INET_ADDRSTRLEN];  // space to hold the IPv4 string
struct sockaddr_in sa;      // pretend this is loaded with something
inet_ntop(AF_INET, &(sa.sin_addr), ip4, INET_ADDRSTRLEN);
printf("The IPv4 address is: %s\n", ip4);

//with ipv6, same thing, use the inet_ntop() fnc, but pass in AF_INET6, &(sa6.sin6_addr), char[...], INET6_...

//(Two macros conveniently hold the size of the string you’ll need to hold the largest IPv4 or IPv6 address: 
// INET_ADDRSTRLEN and INET6_ADDRSTRLEN.)

//Lastly, these functions only work with numeric IP addresses (don't pass in domain names, use getaddrinfo() for that)