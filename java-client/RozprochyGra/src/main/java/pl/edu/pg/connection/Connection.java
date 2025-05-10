package pl.edu.pg.connection;

import pl.edu.pg.game.ExampleGame;

import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.*;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.Arrays;


public class Connection {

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


    //----------------------- Constructors --------------------------

    public Connection(String host, int port) throws Exception {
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


    //------------------- Initializer Functions ---------------------

    public void launch(ExampleGame game) throws Exception {
        this.tcpThread = new Thread(new TcpListener(tcpSocket, tcpIn, game));
        this.udpThread = new Thread(new UdpListener(udpSocket, game));

        this.tcpThread.start();
        this.udpThread.start();
    }


    public void handshake() throws Exception {
        this.tcpSocket.connect(new InetSocketAddress(serverHost, serverPort));
        this.tcpIn = tcpSocket.getInputStream();
        this.tcpOut = tcpSocket.getOutputStream();
        connectTcpToServer();

        this.udpSocket.connect(new InetSocketAddress(InetAddress.getByName("172.17.204.123"), serverPort));
        connectUdpToServer();
    }


    public void connectTcpToServer() throws Exception {
        /* get TCP_OK confirmation from the server */
        byte[] response = getConfirmationResponse(7);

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

        byte[] response = getConfirmationResponse(7);

        if (!new String(response).equals("UDP_OK\0"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("UDP received OK");
    }


    public void awaitStart() throws Exception {
        byte[] response = getConfirmationResponse(5);

        if (!new String(response).equals("START"))
            throw new Exception("invalid server response: " + new String(response));

        System.out.println("START RECEIVED");
    }


    public byte[] getConfirmationResponse(int expectedLength) throws IOException {
        byte[] response = new byte[expectedLength];
        int totalRead = 0;

        while (totalRead < expectedLength) {
            int bytesRead = tcpIn.read(response, totalRead, expectedLength - totalRead);
            if (bytesRead == -1)
                throw new IOException("Unexpected end of stream");

            totalRead += bytesRead;
        }

        return response;
    }


    //--------------------- Gameplay Functions ----------------------

    public void sendSpawn(int objId, short hp, int x, int y) throws IOException {
        ByteBuffer buffer = ByteBuffer.allocate(15); // 1 + 4 + 2 + 4 + 4 = 15 bytes
        buffer.order(ByteOrder.BIG_ENDIAN);

        buffer.put((byte)'S');
        buffer.putInt(objId);
        buffer.putShort(hp);
        buffer.putInt(x);
        buffer.putInt(y);

        tcpOut.write(buffer.array());
    }

    public void sendDamage(int attackerId, int attackedId, short dmgVal) throws IOException {
        ByteBuffer buffer = ByteBuffer.allocate(11); // 1 + 4 + 4 + 2 = 11 bytes
        buffer.order(ByteOrder.BIG_ENDIAN);

        buffer.put((byte)'D');
        buffer.putInt(attackerId);
        buffer.putInt(attackedId);
        buffer.putShort(dmgVal);

        tcpOut.write(buffer.array());
    }

    public void sendMove(int objId, int x, int y) throws IOException {
       ByteBuffer buffer = ByteBuffer.allocate(13); // 1 + 4 + 4 + 4 = 13 bytes
       buffer.order(ByteOrder.BIG_ENDIAN);

       buffer.put((byte)'M');
       buffer.putInt(objId);
       buffer.putInt(x);
       buffer.putInt(y);

       DatagramPacket packet = new DatagramPacket(buffer.array(), buffer.array().length);

       udpSocket.send(packet);
    }

    public void sendMoveTest(int objId, int x, int y) throws IOException {
       ByteBuffer buffer = ByteBuffer.allocate(13); // 1 + 4 + 4 + 4 = 13 bytes
       buffer.order(ByteOrder.BIG_ENDIAN);

       buffer.put((byte)'M');
       buffer.putInt(objId);
       buffer.putInt(x);
       buffer.putInt(y);

       tcpOut.write(buffer.array());
    }
}
