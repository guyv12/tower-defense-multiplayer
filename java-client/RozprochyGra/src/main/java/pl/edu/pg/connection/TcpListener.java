package pl.edu.pg.connection;

import pl.edu.pg.game.example.ExampleGame;
import pl.edu.pg.game.example.ExampleGameObject;

import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.Socket;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.Arrays;

public class TcpListener implements Runnable {

    private final Socket socket;
    private final InputStream in;
    private final ExampleGame myGame;


    //----------------------- Constructors --------------------------

    public TcpListener(Socket socket, InputStream in, ExampleGame game) {
        this.socket = socket;
        this.in = in;
        this.myGame = game;
    }


    //------------------------- Functions ---------------------------

    @Override
    public void run() {
        try {
            final int objSize = 14;
            BufferedInputStream bin = new BufferedInputStream(in);
            ByteArrayOutputStream messageBuffer = new ByteArrayOutputStream();

            byte[] tmp = new byte[1024];
            int read;

            while ((read = bin.read(tmp)) != -1) {
                messageBuffer.write(tmp, 0, read);
                byte[] fullData = messageBuffer.toByteArray();

                int offset = 0;
                while (fullData.length - offset >= objSize) {
                    byte[] singleObj = Arrays.copyOfRange(fullData, offset, offset + objSize);
                    parseIncomingData(singleObj);
                    offset += objSize;
                }

                // Keep leftover bytes
                messageBuffer.reset();
                if (offset < fullData.length) {
                    messageBuffer.write(fullData, offset, fullData.length - offset);
                }
            }
        } catch (IOException e) {
            throw new RuntimeException(e);
        }
    }



    public void parseIncomingData(byte[] data) {
        int objSize = 14;
        ByteBuffer buffer = ByteBuffer.wrap(data);
        buffer.order(ByteOrder.BIG_ENDIAN); // because of the network layer

        while (buffer.remaining() >= objSize) {
            int id = buffer.getInt();
            int hp = buffer.getShort() & 0xFFFF; // to keep it unsigned
            int x = buffer.getInt();
            int y = buffer.getInt();

            ExampleGameObject obj = new ExampleGameObject(id, x, y, hp,
                    myGame.getCellSize(), myGame.getCellSize(), myGame.getColor());
            myGame.modifyGameData(obj);
        }
    }
}
