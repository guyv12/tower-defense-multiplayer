package pl.edu.pg;

import pl.edu.pg.connection.Connection;
import pl.edu.pg.game.towerdefense.records.GameConfig;
import pl.edu.pg.panels.*;

import javax.swing.*;
import java.awt.*;


public class App {

    private final Connection connection;

    private final JFrame frame;
    private final CardLayout layout;
    private final JPanel layoutPanel;

    private final MenuPanel menuPanel;
    private final LobbyPanel lobbyPanel;
    private final GamePanel gamePanel;



    public static void main(String[] args) {
        SwingUtilities.invokeLater(App::new);
    }


    public App() {
        frame = new JFrame();
        layout = new CardLayout();
        layoutPanel = new JPanel(layout);

        initFrame();

        menuPanel = new MenuPanel(frame.getWidth(), frame.getHeight(), this::runGame);
        lobbyPanel = new LobbyPanel(frame.getWidth(), frame.getHeight());
        gamePanel = new GamePanel(frame.getWidth(), frame.getHeight());

        initLayout();

        // TODO: Later move to runGame function - for user to choose the host and port number / make it from main args?.
        try {
            connection = new Connection("localhost", 2000);
        } catch (Exception e) {
            throw new RuntimeException(e);
        }
    }


    //------------------- Initializer Functions ---------------------

    private void initFrame() {
        frame.setContentPane(layoutPanel);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(1600, 900);
        frame.setVisible(true);
    }

    private void initLayout() {
        layoutPanel.add(menuPanel, "menu");
        layoutPanel.add(lobbyPanel, "lobby");
        layoutPanel.add(gamePanel, "game");

        layout.show(layoutPanel, "menu");
    }


    //-------------------- Important Functions ---------------------

    private void runGame() {
        layout.show(layoutPanel, "lobby");

        new Thread(() -> {
            try {
                connection.handshake();
                GameConfig config = connection.getGameDetails();
                connection.awaitStart();

                /* Ensure Lobby Visibility */
                Thread.sleep(500);

                SwingUtilities.invokeLater(() -> {
                    layout.show(layoutPanel, "game");
                    gamePanel.startGame(config, connection);
                });
            } catch (Exception e) {
                System.err.println(e.getMessage());
                // TODO: Show error dialog or return to lobby
            }
        }).start();
    }
}