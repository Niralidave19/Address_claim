#ifndef NODE_PUBLIC_H
#define NODE_PUBLIC_H
    typedef struct node_t{
        int(*init_hdlr)(struct node_t *node);
        int(*send_hdlr)(struct node_t *node);
        int(*recv_hdlr)(struct node_t *node);
        void(*cleanup_hdlr)(struct node_t *node);
        int sock; // represents the fd returned by the socket() function call
        char *rcv_buffer;
        char *send_buffer;
        char type;
    } node_t;

#endif // NODE_PUBLIC_H