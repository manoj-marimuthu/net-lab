## Network lab

In this repository, I explore various networking concepts related
to communication, protocols, vulnerabilities and more. I will be
adding more and more as I learn. As of now, Available topics are

<table>
    <tr>
        <td>Lab</td>
        <td>Contents</td>
    </tr>
    <tr>
        <td>ARP</td>
        <td>Implementation of a linux userspace program in C that handles ARP packet construction,
            deduction and transmission using sockets between 2 programs, sender and listener. The project 
            also involves sending packets and receiveing them to the kernel and analysing them.   
        </td>
    </tr>
    <tr>
        <td>ICMP</td>
        <td>
            Implementation of a linux userspace program in C that constructs an ICMP request manually by handling the
            ethernet header, IP header (version 4) and ICMP header along with a small payload. It then sends the request
            to a given destination IP and MAC. It then also checks for ICMP reply and ignores any other frames infinitely.
        </td>
    </tr>
    <tr>
        <td>TCP</td>
        <td>Implementation of a linux userspace program in C that constructs TCP packets and communicates. 
        It has 3 sub-projects, a basic server client program, a sequential chat app and a port scanner. Manual construction
        of packets at this point was too deep and hence I let the kernel APIs handle it using AF_INET and SOCK_STREAM.</td>
    </tr>
</table>

### Author

Manoj K M
