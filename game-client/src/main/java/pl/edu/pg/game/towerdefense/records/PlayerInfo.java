package pl.edu.pg.game.towerdefense.records;

import java.awt.*;


public record PlayerInfo(int playerId, Color playerColor) {

    public PlayerInfo(int playerId) {
        this(playerId, getColor(playerId));
    }

    private static Color getColor(int playerId) {
        return switch (playerId) {
            case 1 -> Color.BLUE;
            case 2 -> Color.RED;
            case 3 -> Color.GREEN;
            case 4 -> Color.WHITE;
            default -> Color.MAGENTA;
        };
    }
}