package cinema;

import javax.swing.*;
import java.awt.*;

public final class LoginFrame extends JFrame {
    private final AppContext context;
    private final JTextField username = new JTextField(18);
    private final JPasswordField password = new JPasswordField(18);

    public LoginFrame(AppContext context) {
        this.context = context;
        setTitle("Cinema Booking System — Login");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setSize(440, 320);
        setLocationRelativeTo(null);
        setResizable(false);
        JPanel root = new JPanel(new BorderLayout(18, 18));
        root.setBorder(BorderFactory.createEmptyBorder(28, 34, 28, 34));
        JLabel title = new JLabel("Cinema Booking System", SwingConstants.CENTER);
        title.setFont(title.getFont().deriveFont(Font.BOLD, 24f));
        root.add(title, BorderLayout.NORTH);
        JPanel form = new JPanel(new GridLayout(2, 2, 12, 12));
        form.add(new JLabel("Username")); form.add(username);
        form.add(new JLabel("Password")); form.add(password);
        root.add(form, BorderLayout.CENTER);
        JPanel actions = new JPanel(new FlowLayout(FlowLayout.CENTER, 12, 0));
        JButton login = new JButton("Login");
        JButton register = new JButton("Register");
        actions.add(login); actions.add(register);
        root.add(actions, BorderLayout.SOUTH);
        login.addActionListener(e -> doLogin());
        password.addActionListener(e -> doLogin());
        register.addActionListener(e -> doRegister());
        setContentPane(root);
    }
    private void doLogin() {
        try {
            User user = context.userService.login(username.getText(), new String(password.getPassword()));
            context.save();
            dispose();
            new MainFrame(context, user).setVisible(true);
        } catch (AuthException ex) {
            JOptionPane.showMessageDialog(this, ex.getMessage(), "Login failed", JOptionPane.WARNING_MESSAGE);
        }
    }
    private void doRegister() {
        JTextField name = new JTextField();
        JPasswordField pass = new JPasswordField();
        JPanel panel = new JPanel(new GridLayout(2, 2, 8, 8));
        panel.add(new JLabel("Username (3-16 characters)")); panel.add(name);
        panel.add(new JLabel("Password (6+ characters)")); panel.add(pass);
        if (JOptionPane.showConfirmDialog(this, panel, "Create customer account", JOptionPane.OK_CANCEL_OPTION) == JOptionPane.OK_OPTION) {
            try {
                context.userService.register(name.getText(), new String(pass.getPassword()));
                context.save();
                JOptionPane.showMessageDialog(this, "Account created. Please log in.");
            } catch (InvalidInputException ex) {
                JOptionPane.showMessageDialog(this, ex.getMessage(), "Registration failed", JOptionPane.WARNING_MESSAGE);
            }
        }
    }
}
