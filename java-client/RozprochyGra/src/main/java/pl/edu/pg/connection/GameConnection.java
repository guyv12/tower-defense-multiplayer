package pl.edu.pg.connection;

import pl.edu.pg.game.ExampleGame;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.DatagramSocket;
import java.net.DatagramPacket;
import java.net.InetAddress;
import java.net.Socket;


public class GameConnection {

    /* Server data */
    private final InetAddress serverHost;
    private final int serverPort;

    /* My data */
    private final Socket tcpSocket;
    private final InputStream tcpIn;
    private final OutputStream tcpOut;

    private final DatagramSocket udpSocket;

    private final Thread tcpThread;
    private final Thread udpThread;


    public GameConnection(String host, int port, ExampleGame game) throws Exception {
        this.serverHost = InetAddress.getByName(host);
        this.serverPort = port;

        this.tcpSocket = new Socket(host, port);
        this.tcpIn = tcpSocket.getInputStream();
        this.tcpOut = tcpSocket.getOutputStream();

        this.udpSocket = new DatagramSocket();

        this.tcpThread = new Thread(new TcpListener(tcpSocket, tcpIn, game));
        this.udpThread = new Thread(new UdpListener(udpSocket, game));
    }


    public void closeConection() throws Exception {
        this.tcpSocket.close();
        this.tcpIn.close();
        this.tcpOut.close();

        this.udpSocket.close();

        this.tcpThread.join();
        this.udpThread.join();
    }


    public void launchGameConnection() throws Exception {
        connectTcpToServer();
        connectUdpToServer();

        this.tcpThread.start();
        this.udpThread.start();
    }


    public void connectTcpToServer() throws Exception {
        /* get TCP_OK confirmation from the server */
        byte[] response;
        response = tcpIn.readAllBytes();
        if (!new String(response).equals("TCP_OK\0"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("TCP received OK");
    }


    public void connectUdpToServer() throws Exception {
        udpSocket.connect(serverHost, serverPort);

        /* get UDP_OK confirmation from the server */
        byte[] okUdpMsg = new byte[]{'O','K'};
        DatagramPacket connInitializer = new DatagramPacket(okUdpMsg, okUdpMsg.length, serverHost, serverPort);
        udpSocket.send(connInitializer);

        byte[] response;
        response = tcpIn.readAllBytes();
        if (!new String(response).equals("UDP_OK\0"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("UDP received OK");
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
