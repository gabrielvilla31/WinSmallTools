using System.ComponentModel;

namespace WinSmallToolsEdit;

public sealed class MainForm : Form
{
    private readonly TextBox _txtConfigPath = new() { Dock = DockStyle.Fill };
    private readonly TextBox _txtDefaultWallpaper = new() { Dock = DockStyle.Fill };
    private readonly TextBox _txtFolderPath = new() { Dock = DockStyle.Fill };
    private readonly NumericUpDown _numDisplay1 = new() { Minimum = 0, Maximum = 32, Dock = DockStyle.Left, Width = 80 };
    private readonly NumericUpDown _numDisplay2 = new() { Minimum = 0, Maximum = 32, Dock = DockStyle.Left, Width = 80 };
    private readonly NumericUpDown _numDisplay3 = new() { Minimum = 0, Maximum = 32, Dock = DockStyle.Left, Width = 80 };
    private readonly DataGridView _gridTriplets = new() { Dock = DockStyle.Fill, AutoGenerateColumns = true };
    private readonly DataGridView _gridNodes = new() { Dock = DockStyle.Fill, AutoGenerateColumns = true };

    private WinSmallToolsConfig _config = new();
    private readonly BindingSource _tripletsSource = new();
    private readonly BindingSource _nodesSource = new();

    public MainForm()
    {
        Text = "WinSmallTools Config Editor";
        Width = 1100;
        Height = 750;
        StartPosition = FormStartPosition.CenterScreen;

        var root = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 3
        };
        root.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 45));
        root.RowStyles.Add(new RowStyle(SizeType.Percent, 55));

        root.Controls.Add(CreateTopPanel(), 0, 0);
        root.Controls.Add(CreateWallpaperPanel(), 0, 1);
        root.Controls.Add(CreateStreamDeckPanel(), 0, 2);

        Controls.Add(root);
    }

    private Control CreateTopPanel()
    {
        var panel = new TableLayoutPanel
        {
            Dock = DockStyle.Top,
            AutoSize = true,
            ColumnCount = 5,
            Padding = new Padding(8)
        };
        panel.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 90));
        panel.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
        panel.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 100));
        panel.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 100));
        panel.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 100));

        var btnBrowse = new Button { Text = "Browse" };
        btnBrowse.Click += (_, _) => BrowseConfig();

        var btnLoad = new Button { Text = "Load" };
        btnLoad.Click += (_, _) => LoadConfigFromPath();

        var btnSave = new Button { Text = "Save" };
        btnSave.Click += (_, _) => SaveConfigToPath();

        panel.Controls.Add(new Label { Text = "Config", AutoSize = true, Anchor = AnchorStyles.Left }, 0, 0);
        panel.Controls.Add(_txtConfigPath, 1, 0);
        panel.Controls.Add(btnBrowse, 2, 0);
        panel.Controls.Add(btnLoad, 3, 0);
        panel.Controls.Add(btnSave, 4, 0);

        return panel;
    }

    private Control CreateWallpaperPanel()
    {
        var group = new GroupBox
        {
            Text = "Wallpaper Setter",
            Dock = DockStyle.Fill,
            Padding = new Padding(8)
        };

        var layout = new TableLayoutPanel
        {
            Dock = DockStyle.Fill,
            ColumnCount = 1,
            RowCount = 3
        };
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
        layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));

        var top = new TableLayoutPanel
        {
            Dock = DockStyle.Top,
            AutoSize = true,
            ColumnCount = 2
        };
        top.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 170));
        top.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100));
        top.Controls.Add(new Label { Text = "Default wallpaper path", AutoSize = true, Anchor = AnchorStyles.Left }, 0, 0);
        top.Controls.Add(_txtDefaultWallpaper, 1, 0);
        top.Controls.Add(new Label { Text = "Triplet folder path", AutoSize = true, Anchor = AnchorStyles.Left }, 0, 1);
        top.Controls.Add(_txtFolderPath, 1, 1);

        var displays = new FlowLayoutPanel { Dock = DockStyle.Top, AutoSize = true };
        displays.Controls.Add(new Label { Text = "display1" });
        displays.Controls.Add(_numDisplay1);
        displays.Controls.Add(new Label { Text = "display2" });
        displays.Controls.Add(_numDisplay2);
        displays.Controls.Add(new Label { Text = "display3" });
        displays.Controls.Add(_numDisplay3);

        _tripletsSource.DataSource = _config.WallpaperSetter.Triplets;
        _gridTriplets.DataSource = _tripletsSource;

        layout.Controls.Add(top, 0, 0);
        layout.Controls.Add(displays, 0, 1);
        layout.Controls.Add(_gridTriplets, 0, 2);

        group.Controls.Add(layout);
        return group;
    }

    private Control CreateStreamDeckPanel()
    {
        var group = new GroupBox
        {
            Text = "StreamDeck Server",
            Dock = DockStyle.Fill,
            Padding = new Padding(8)
        };

        _nodesSource.DataSource = _config.StreamDeckServer.Nodes;
        _gridNodes.DataSource = _nodesSource;

        group.Controls.Add(_gridNodes);
        return group;
    }

    private void BrowseConfig()
    {
        using var dialog = new OpenFileDialog
        {
            Filter = "XML files (*.xml)|*.xml|All files (*.*)|*.*",
            CheckFileExists = true
        };

        if (dialog.ShowDialog(this) == DialogResult.OK)
        {
            _txtConfigPath.Text = dialog.FileName;
        }
    }

    private void LoadConfigFromPath()
    {
        if (string.IsNullOrWhiteSpace(_txtConfigPath.Text) || !File.Exists(_txtConfigPath.Text))
        {
            MessageBox.Show(this, "Select a valid config file path.", "Load", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        try
        {
            _config = WinSmallToolsConfig.Load(_txtConfigPath.Text);
            BindConfigToUi();
        }
        catch (Exception ex)
        {
            MessageBox.Show(this, ex.Message, "Load error", MessageBoxButtons.OK, MessageBoxIcon.Error);
        }
    }

    private void SaveConfigToPath()
    {
        if (string.IsNullOrWhiteSpace(_txtConfigPath.Text))
        {
            MessageBox.Show(this, "Provide a config file path.", "Save", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            return;
        }

        try
        {
            CopyUiToConfig();
            _config.Save(_txtConfigPath.Text);
            MessageBox.Show(this, "Config saved.", "Save", MessageBoxButtons.OK, MessageBoxIcon.Information);
        }
        catch (Exception ex)
        {
            MessageBox.Show(this, ex.Message, "Save error", MessageBoxButtons.OK, MessageBoxIcon.Error);
        }
    }

    private void BindConfigToUi()
    {
        _txtDefaultWallpaper.Text = _config.WallpaperSetter.DefaultWallpaperPath;
        _txtFolderPath.Text = _config.WallpaperSetter.FolderPath;
        _numDisplay1.Value = ClampToRange(_config.WallpaperSetter.Display1, _numDisplay1.Minimum, _numDisplay1.Maximum);
        _numDisplay2.Value = ClampToRange(_config.WallpaperSetter.Display2, _numDisplay2.Minimum, _numDisplay2.Maximum);
        _numDisplay3.Value = ClampToRange(_config.WallpaperSetter.Display3, _numDisplay3.Minimum, _numDisplay3.Maximum);

        _tripletsSource.DataSource = _config.WallpaperSetter.Triplets;
        _nodesSource.DataSource = _config.StreamDeckServer.Nodes;

        _gridTriplets.DataSource = _tripletsSource;
        _gridNodes.DataSource = _nodesSource;

        _gridTriplets.Refresh();
        _gridNodes.Refresh();
    }

    private void CopyUiToConfig()
    {
        _config.WallpaperSetter.DefaultWallpaperPath = _txtDefaultWallpaper.Text.Trim();
        _config.WallpaperSetter.FolderPath = _txtFolderPath.Text.Trim();
        _config.WallpaperSetter.Display1 = Decimal.ToInt32(_numDisplay1.Value);
        _config.WallpaperSetter.Display2 = Decimal.ToInt32(_numDisplay2.Value);
        _config.WallpaperSetter.Display3 = Decimal.ToInt32(_numDisplay3.Value);
    }

    private static decimal ClampToRange(int value, decimal min, decimal max)
    {
        var d = (decimal)value;
        if (d < min) return min;
        if (d > max) return max;
        return d;
    }
}
