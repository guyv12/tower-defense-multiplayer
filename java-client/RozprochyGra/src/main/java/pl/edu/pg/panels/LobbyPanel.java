package pl.edu.pg.panels;

import javax.swing.*;
import java.awt.*;


public class LobbyPanel extends JPanel {

    public LobbyPanel(int width, int height) {
        this.setPreferredSize(new Dimension(width, height));
        this.setBackground(Color.BLUE);
        this.setFocusable(true);

        /* render lobby image or some shit */
    }
}
