package pl.edu.pg.connection;

import pl.edu.pg.game.example.ExampleGame;

import java.net.DatagramSocket;

public class UdpListener implements Runnable {

    private final DatagramSocket socket;
    private final ExampleGame myGame;


    //----------------------- Constructors --------------------------

    public UdpListener(DatagramSocket socket, ExampleGame game) {
        this.socket = socket;
        this.myGame = game;
    }


    //------------------------- Functions ---------------------------

    @Override
    public void run() {

    }
}
