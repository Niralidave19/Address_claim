#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "node_defs.h"
#include "node_public.h"

int node_revc(node_t *node) {
    struct sockaddr_in from;
    int rc;
    int fromlen = sizeof(from);
    //recvfrom returns the number of bytes written into buffer
    rc = recvfrom(node->sock, node->rcv_buffer, BUFFLEN - 1, 0, (struct sockaddr*)&from, &fromlen);
    if (rc < 0) {
        printf("recvfrom failed");
        return 1;
    }
    node->rcv_buffer[rc] = '\0';
    return 0;
}

int node_send(node_t *node) {
    int msg_len = (int)strlen(node->send_buffer);
    struct sockaddr_in dest;
    int rc; 

    dest.sin_family = AF_INET;
    dest.sin_port   = htons(PORT);
    dest.sin_addr.s_addr = inet_addr("192.168.1.2");
    
    rc = sendto(node->sock, node->send_buffer, msg_len, 0, (struct sockaddr*)&dest, sizeof(dest));
    if (rc < 0) {
        printf("sendto failed:");
    } else {
        printf("Broadcast sent (%d bytes) to %s:%u\n", rc, inet_ntoa(dest.sin_addr), PORT);
    }
    return 0;
}

/* */
void node_cleanup(struct node_t *node){
    close(node->sock);
}

/* */
int node_init(struct node_t *node){
    int enable = 1,rc;
    struct sockaddr_in local;
    //create a socket for the node - tied to UDP
    node->sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(node->sock == -1){
        printf("socket failed:");
        return 1;
        node_cleanup(node);
    }
    // Broadcast option enabled for the socket - Node broadcast node by default
    rc = setsockopt(node->sock, SOL_SOCKET, SO_BROADCAST, (const char*)&enable, sizeof(enable));
    if(rc < 0){
        printf("Braodcast option setting failed");
        return 1;
    }
    // only if the node is a receiver bind the ip address and port number
    if(node->type == RECEIVER){
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = INADDR_ANY;
        local.sin_port = htons(PORT); //htons takes care of the little endian and big endiannes of the port
        rc = bind(node->sock, (struct sockaddr*)&local, sizeof(local));
        if(rc < 0){
            printf("Braodcast option setting failed");
            return 1;
        }
    }
    return 0;
}