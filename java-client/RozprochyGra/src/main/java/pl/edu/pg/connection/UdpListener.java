package pl.edu.pg.connection;

import pl.edu.pg.game.ExampleGame;

import java.net.DatagramSocket;

public class UdpListener implements Runnable {

    private final DatagramSocket socket;
    private final ExampleGame myGame;


    public UdpListener(DatagramSocket socket, ExampleGame game) {
        this.socket = socket;
        this.myGame = game;
    }


    @Override
    public void run() {

    }


    public void modifyGameData() {

    }


    public void interpolateData() {
        /* To be done */
    }
}
