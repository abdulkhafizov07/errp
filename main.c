#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080

const char *html_content =
    "<!doctype html>\n"
    "<html lang=\"en\">\n"
    "<head>\n"
    "  <meta charset=\"utf-8\" />\n"
    "  <title>Service Not Found</title>\n"
    "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\" "
    "/>\n"
    "  <meta name=\"robots\" content=\"noindex,nofollow\" />\n"
    "  <style>\n"
    "    body { font-family: sans-serif; text-align:center; padding:50px; "
    "background:#0f172a; color:#e5e7eb; }\n"
    "    h1 { font-size:28px; }\n"
    "    code { color:#38bdf8; background:#020617; padding:4px 8px; "
    "border-radius:4px; }\n"
    "  </style>\n"
    "</head>\n"
    "<body>\n"
    "  <h1>Service Not Found</h1>\n"
    "  <p>There are no routing rules configured for:</p>\n"
    "  <code id=\"host\">unknown</code>\n"
    "  <p class=\"hint\">Check your server configuration.</p>\n"
    "  <script>\n"
    "    document.getElementById('host').textContent = "
    "window.location.hostname;\n"
    "  </script>\n"
    "</body>\n"
    "</html>\n";

int main() {
  int server_fd, new_socket;
  struct sockaddr_in address;
  int addrlen = sizeof(address);

  char buffer[1024] = {0};
  char response[4096];

  snprintf(response, sizeof(response),
           "HTTP/1.1 200 OK\r\n"
           "Content-Type: text/html; charset=UTF-8\r\n"
           "Content-Length: %zu\r\n"
           "Connection: close\r\n"
           "\r\n%s",
           strlen(html_content), html_content);

  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(server_fd, 10) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  printf("Server running on port %d...\n", PORT);

  while (1) {
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                             (socklen_t *)&addrlen)) < 0) {
      perror("accept");
      continue;
    }

    read(new_socket, buffer, sizeof(buffer));
    write(new_socket, response, strlen(response));
    close(new_socket);
  }

  return 0;
}
