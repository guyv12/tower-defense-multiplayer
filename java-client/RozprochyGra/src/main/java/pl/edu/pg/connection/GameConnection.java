package pl.edu.pg.connection;

import pl.edu.pg.game.ExampleGame;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.*;


public class GameConnection {

    /* Server data */
    private final InetAddress serverHost;
    private final int serverPort;

    /* My data */
    private final Socket tcpSocket;
    private InputStream tcpIn;
    private OutputStream tcpOut;

    private final DatagramSocket udpSocket;

    private Thread tcpThread;
    private Thread udpThread;


    public GameConnection(String host, int port) throws Exception {
        this.serverHost = InetAddress.getByName(host);
        this.serverPort = port;

        this.tcpSocket = new Socket();
        this.udpSocket = new DatagramSocket();
    }


    public void closeConection() throws Exception {
        this.tcpSocket.close();
        this.tcpIn.close();
        this.tcpOut.close();

        this.udpSocket.close();

        this.tcpThread.join();
        this.udpThread.join();
    }


    public void launchGameConnection(ExampleGame game) throws Exception {
        this.tcpSocket.connect(new InetSocketAddress(serverHost, serverPort));
        this.tcpIn = tcpSocket.getInputStream();
        this.tcpOut = tcpSocket.getOutputStream();
        connectTcpToServer();

        this.udpSocket.connect(new InetSocketAddress(InetAddress.getByName("172.17.204.123"), serverPort));
        connectUdpToServer();

        this.tcpThread = new Thread(new TcpListener(tcpSocket, tcpIn, game));
        this.udpThread = new Thread(new UdpListener(udpSocket, game));
        this.tcpThread.start();
        this.udpThread.start();
    }


    public void connectTcpToServer() throws Exception {
        /* get TCP_OK confirmation from the server */
        byte[] response = getConfirmationResponse();

        if (!new String(response).equals("TCP_OK\0"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("TCP received OK");
    }


    public void connectUdpToServer() throws Exception {
        /* get UDP_OK confirmation from the server */
        byte[] okUdpMsg = new byte[]{'O','K'};
        DatagramPacket connInitializer = new DatagramPacket(okUdpMsg, okUdpMsg.length);
        udpSocket.send(connInitializer);
        System.out.println("sent UDP init");

        byte[] response = getConfirmationResponse();

        if (!new String(response).equals("UDP_OK\0"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("UDP received OK");
    }


    public byte[] getConfirmationResponse() throws IOException {
        byte[] response = new byte[7];
        int totalRead = 0;

        while (totalRead < 7) {
            int bytesRead = tcpIn.read(response, totalRead, 7 - totalRead);
            if (bytesRead == -1)
                throw new IOException("Unexpected end of stream");

            totalRead += bytesRead;
        }

        return response;
    }


    public void sendSpawn(int objId, int hp, int x, int y) throws IOException {
        byte[] data = new byte[]{'S', (byte)objId, (byte)hp, (byte)x, (byte)y};

        tcpOut.write(data);
    }

    public void sendDamage(int attackerId, int attackedId, int dmgVal) throws IOException {
        byte[] data = new byte[]{'D', (byte)attackerId, (byte)attackedId, (byte)dmgVal};

        tcpOut.write(data);
    }

    public void sendMove(int objId, int x, int y) throws IOException {
       byte[] data = new byte[]{'M', (byte)objId, (byte)x, (byte)y};
       DatagramPacket packet = new DatagramPacket(data, data.length);

       udpSocket.send(packet);
    }

    public void sendMoveTest(int objId, int x, int y) throws IOException {
       byte[] data = new byte[]{'M', (byte)objId, (byte)x, (byte)y};

       tcpOut.write(data);
    }
}
