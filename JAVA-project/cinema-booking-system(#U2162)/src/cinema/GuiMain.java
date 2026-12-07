package cinema;

import javax.swing.*;
import java.awt.*;

/** GUI entry point. */
public final class GuiMain {
    private GuiMain() {}
    public static void main(String[] args) {
        SwingUtilities.invokeLater(() -> {
            try { UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName()); }
            catch (Exception ignored) {}
            AppContext context = new AppContext();
            new LoginFrame(context).setVisible(true);
        });
    }
}
