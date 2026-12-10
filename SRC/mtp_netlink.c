#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <net/if.h>

#include "mtp_netlink.h"   // ADDED (MR-MTP): BUFFER_SIZE and handle_link_down/up declarations

// Function to process netlink messages
// NOTE: msg_len must be the number of bytes actually returned by recv(),
// not the size of the buffer -- recv() rarely fills the whole buffer, and
// telling NLMSG_OK there's more data than was really received causes it
// to walk past the real message into stale/uninitialized memory.
void process_netlink_message(struct nlmsghdr *nlh, ssize_t msg_len) {
    while (NLMSG_OK(nlh, msg_len)) {
        if (nlh->nlmsg_type == NLMSG_DONE) {
            break;
        } else if (nlh->nlmsg_type == RTM_NEWLINK || nlh->nlmsg_type == RTM_DELLINK) {
            struct ifinfomsg *ifi = NLMSG_DATA(nlh);
            char if_name[IFNAMSIZ];
            if_indextoname(ifi->ifi_index, if_name);

            if (ifi->ifi_flags & IFF_RUNNING) {
                printf("Interface %s is UP\n", if_name);
                handle_link_up(if_name);     // ADDED (MR-MTP)
            } else {
                printf("Interface %s is DOWN\n", if_name);
                // Handle the failure here
                handle_link_down(if_name);   // ADDED (MR-MTP)
            }
        }
        msg_len -= NLMSG_ALIGN(nlh->nlmsg_len);
        nlh = (struct nlmsghdr *)((char *)nlh + NLMSG_ALIGN(nlh->nlmsg_len));

    }
}