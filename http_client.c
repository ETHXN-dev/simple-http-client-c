#include <netdb.h> // For gethostbyname() - resolves domain names to IP addresses
#include <netinet/in.h> // For struct sockaddr_in - defines IPv4 socket address structure
#include <stdio.h>  // For printf() - printing output to console
#include <string.h> // For memset(), memcpy(), strlen() - string/memory utilities
#include <sys/socket.h> // For socket(), connect(), send(), recv() - core networking functions
#include <unistd.h> // For close() - closes file descriptors (including sockets)

int main() {
  // --- STEP 1: CREATE A SOCKET ---
  // A socket is like opening a "door" to the network.
  // socket() returns an integer (file descriptor) representing this open
  // connection. AF_INET = IPv4 addresses, SOCK_STREAM = TCP (reliable, ordered
  // data), 0 = default protocol (TCP)
  int sock_fd = socket(AF_INET, SOCK_STREAM, 0);

  // Check if socket creation failed (returns -1 on error)
  if (sock_fd == -1) {
    printf("Error: Could not create socket!\n");
    return 1;
  }

  // --- STEP 2: RESOLVE THE DOMAIN NAME TO AN IP ADDRESS ---
  // Computers communicate using IP addresses (numbers), not domain names
  // (text). gethostbyname() looks up the IP for "example.com".
  char *hostname = "example.com";
  struct hostent *host = gethostbyname(hostname);

  // If the hostname couldn't be resolved, host will be NULL
  if (host == NULL) {
    printf("Error: Could not resolve hostname '%s'!\n", hostname);
    return 1;
  }

  // --- STEP 3: PREPARE THE SERVER ADDRESS STRUCTURE ---
  // We need to package the IP and port into a format the OS understands.
  // struct sockaddr_in is the structure for IPv4 socket addresses.
  struct sockaddr_in server_addr;

  // Clear the structure to avoid garbage data (set all bytes to 0)
  memset(&server_addr, 0, sizeof(server_addr));

  // Set the address family to IPv4
  server_addr.sin_family = AF_INET;

  // Set the port number (80 for HTTP).
  // htons() converts from "Host Byte Order" to "Network Byte Order"
  // (big-endian).
  server_addr.sin_port = htons(80);

  // Copy the IP address from the hostent structure into our server_addr.
  // host->h_addr_list[0] is the first IP address found for the domain.
  // host->h_length is the length of that IP address (usually 4 bytes for IPv4).
  memcpy(&server_addr.sin_addr, host->h_addr_list[0], host->h_length);

  // --- STEP 4: CONNECT TO THE SERVER ---
  // Now that we have the socket and the address, we can establish a TCP
  // connection. This performs the "three-way handshake" (SYN, SYN-ACK, ACK).
  int result =
      connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Check if connection failed
  if (result == -1) {
    printf("Error: Could not connect to server!\n");
    return 1;
  }

  // --- STEP 5: SEND THE HTTP REQUEST ---
  // HTTP is a text-based protocol. We send a GET request to ask for the
  // homepage ("/").
  // \r\n is the standard line ending in HTTP.
  // The empty line at the end signals the end of the headers.
  const char *request = "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n";

  // send() pushes the request data out through the socket.
  // strlen(request) tells it how many bytes to send.
  if (send(sock_fd, request, strlen(request), 0) == -1) {
    printf("Error: Could not send request!\n");
    return 1;
  }

  // --- STEP 6: RECEIVE THE RESPONSE ---
  // The server will send back an HTTP response (headers + HTML body).
  // We use a buffer to store the incoming data.
  char buffer[1024];
  int bytes_received = recv(sock_fd, buffer, sizeof(buffer), 0);

  // Check if receiving data failed
  if (bytes_received == -1) {
    printf("Error: Could not receive response!\n");
    return 1;
  }

  // recv() does NOT add a null terminator (\0) at the end of the data.
  // We must add it manually so printf() can treat it as a proper C string.
  buffer[bytes_received] = '\0';

  // Print the raw HTTP response (headers and body)
  printf("Response:\n%s\n", buffer);

  // --- STEP 7: CLEAN UP ---
  // Close the socket to free up system resources.
  // This is like hanging up the phone after a call.
  close(sock_fd);

  return 0;
}
