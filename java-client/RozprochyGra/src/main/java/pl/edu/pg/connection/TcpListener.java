package pl.edu.pg.connection;

import pl.edu.pg.game.ExampleGame;
import pl.edu.pg.game.ExampleGameObject;

import java.io.IOException;
import java.io.InputStream;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;

public class TcpListener implements Runnable {

    private final Socket socket;
    private final InputStream in;
    private final ExampleGame myGame;


    public TcpListener(Socket socket, InputStream in, ExampleGame game) {
        this.socket = socket;
        this.in = in;
        this.myGame = game;
    }


    @Override
    public void run() {

        while (true) {

            try {
                byte[] dataRead = in.readAllBytes();
                parseIncomingData(dataRead);

            } catch (IOException e) {
                throw new RuntimeException(e);
            }
        }
    }


    public void parseIncomingData(byte[] data) {
        int objSize = 14;
        ByteBuffer buffer = ByteBuffer.wrap(data);
        buffer.order(ByteOrder.BIG_ENDIAN); // because of htonl/htons

        while (buffer.remaining() >= objSize) {
            int id = buffer.getInt();
            int hp = buffer.getShort() & 0xFFFF; // to keep it unsigned
            int x = buffer.getInt();
            int y = buffer.getInt();

            ExampleGameObject obj = new ExampleGameObject(id, x, y, hp, myGame.getColor());
            myGame.modifyGameData(obj);
        }
    }
}
