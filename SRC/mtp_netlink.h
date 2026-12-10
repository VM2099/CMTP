#ifndef MTP_NETLINK_H
#define MTP_NETLINK_H

/*
 * INTERFACE INTERRUPT (netlink link events), Rohit's interrupt_intfce.c
 * -----------------------------------------------------------------------------
 * Rohit's code is used as-is. mtp_netlink.c holds his process_netlink_message();
 * his socket/bind and recv lines are in main.c (set-up and epoll loop).
 * The only additions to his code are the two calls marked "ADDED (MR-MTP)".
 * handle_link_down() / handle_link_up() are defined in main.c because they
 * use main.c's globals (cp_head, vop_head, vap_head, mtpConfig, temp_2d_array).
 * -----------------------------------------------------------------------------
 */

#include <sys/types.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>

#define BUFFER_SIZE 4096   // Rohit's value (moved here so main.c can use it too)

// Rohit's function (mtp_netlink.c)
void process_netlink_message(struct nlmsghdr *nlh, ssize_t msg_len);

// MR-MTP's failure / recovery handlers (main.c)
void handle_link_down(char *if_name);
void handle_link_up(char *if_name);

#endif