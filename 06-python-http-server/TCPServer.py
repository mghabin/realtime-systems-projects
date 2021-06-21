import socketserver
import http.server

class MyTCPHandler(http.server.SimpleHTTPRequestHandler):
    def do_GET(self):
        #self.request is the TCP socket connected to the client
        print("Client Address is: {}".format(self.client_address)) #print the client ip & port
        print("Client requested: {}:{}{}".format(HOST,PORT,self.path)) #print the request from client
        print(self.requestline)
        self.send_response(200) #send response to the client to open connection
        if (self.path == "/1"):
            myhtml = "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'><title>ENCS436 Webserver</title></head><body><b> Mohammad Ghabin   -   1161318<b><p> Welcome to our course <i style='color:Green;'>Computer Networks</i><p><p>The Client IP is: " + str(self.client_address[0]) + "  & The PORT is: " + str(self.client_address[1]) + "</p></body></html>"
            file = bytes(myhtml, 'UTF-8')
        elif (self.path == "/2"):
            myhtml = open('index.html', 'r').read()
            file = bytes(myhtml, 'UTF-8')
            self.send_header("Content-type", "text/html")
        elif (self.path == "/3"):
            file = open('image.jpg', 'rb').read()
            self.send_header("Content-type", "image/jpg")
        else:
            errormessage = "ERROR 404 Page not found"
            file = bytes(errormessage, 'UTF-8')
        self.end_headers()
        self.wfile.write(file)

HOST, PORT = "0.0.0.0", 7000 #i changed this from 127.0.0.1 to 0.0.0.0 to run it on another device
http = socketserver.TCPServer((HOST, PORT), MyTCPHandler)
print("Server is ready to receive at: {}:{}".format(HOST,PORT))
http.serve_forever()