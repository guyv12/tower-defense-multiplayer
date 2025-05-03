package pl.edu.pg;

import pl.edu.pg.game.ExampleGame;

import javax.swing.*;
import java.awt.Color;


public class Main {

    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> {
        JFrame frame = new JFrame("Example Grid Game");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setResizable(false);

        ExampleGame game = new ExampleGame(1, Color.RED, 100, 10);
        frame.add(game);
        frame.pack();
        frame.setLocationRelativeTo(null);
        frame.setVisible(true);
        game.requestFocusInWindow();
    });
    }
}