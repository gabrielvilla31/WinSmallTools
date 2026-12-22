using System.ComponentModel;
using System.Linq;
using System.Xml.Linq;

namespace WinSmallToolsEdit;

public sealed class WinSmallToolsConfig
{
    public WallpaperSection WallpaperSetter { get; set; } = new();
    public StreamDeckSection StreamDeckServer { get; set; } = new();

    public static WinSmallToolsConfig Load(string path)
    {
        var doc = XDocument.Load(path);
        var root = doc.Root ?? throw new InvalidOperationException("Missing root config element.");

        var result = new WinSmallToolsConfig();

        var wallpaper = root.Element("wallpaperSetter");
        if (wallpaper is not null)
        {
            var defaultPath = wallpaper.Element("defaultWallpaperPath")?.Attribute("path")?.Value ?? string.Empty;
            result.WallpaperSetter.DefaultWallpaperPath = defaultPath;

            var monitor = wallpaper.Element("monitorDisplay");
            result.WallpaperSetter.Display1 = ParseInt(monitor?.Attribute("display1")?.Value);
            result.WallpaperSetter.Display2 = ParseInt(monitor?.Attribute("display2")?.Value);
            result.WallpaperSetter.Display3 = ParseInt(monitor?.Attribute("display3")?.Value);

            var tripletsNode = wallpaper.Element("backgroungTriplets");
            result.WallpaperSetter.FolderPath = tripletsNode?.Attribute("folderPath")?.Value ?? string.Empty;

            foreach (var t in tripletsNode?.Elements("backgroungTriplet") ?? Enumerable.Empty<XElement>())
            {
                result.WallpaperSetter.Triplets.Add(new WallpaperTriplet
                {
                    Id = ParseInt(t.Attribute("id")?.Value),
                    Wallpaper1 = t.Attribute("wallpaper1")?.Value ?? string.Empty,
                    Wallpaper2 = t.Attribute("wallpaper2")?.Value ?? string.Empty,
                    Wallpaper3 = t.Attribute("wallpaper3")?.Value ?? string.Empty
                });
            }
        }

        var streamDeck = root.Element("streamDeckServer");
        if (streamDeck is not null)
        {
            foreach (var n in streamDeck.Elements("node"))
            {
                result.StreamDeckServer.Nodes.Add(new StreamDeckNode
                {
                    Id = n.Attribute("id")?.Value ?? string.Empty,
                    ActionPress = n.Attribute("actionPress")?.Value ?? string.Empty,
                    ArgPress = n.Attribute("argPress")?.Value ?? string.Empty,
                    ActionHold = n.Attribute("actionHold")?.Value ?? string.Empty,
                    ArgHold = n.Attribute("argHold")?.Value ?? string.Empty
                });
            }
        }

        return result;
    }

    public void Save(string path)
    {
        var doc = new XDocument(
            new XDeclaration("1.0", "utf-8", null),
            new XElement("config",
                new XElement("wallpaperSetter",
                    new XElement("defaultWallpaperPath", new XAttribute("path", WallpaperSetter.DefaultWallpaperPath ?? string.Empty)),
                    new XElement("monitorDisplay",
                        new XAttribute("display1", WallpaperSetter.Display1),
                        new XAttribute("display2", WallpaperSetter.Display2),
                        new XAttribute("display3", WallpaperSetter.Display3)),
                    new XElement("backgroungTriplets",
                        new XAttribute("folderPath", WallpaperSetter.FolderPath ?? string.Empty),
                        WallpaperSetter.Triplets.Select(t =>
                            new XElement("backgroungTriplet",
                                new XAttribute("id", t.Id),
                                new XAttribute("wallpaper1", t.Wallpaper1 ?? string.Empty),
                                new XAttribute("wallpaper2", t.Wallpaper2 ?? string.Empty),
                                new XAttribute("wallpaper3", t.Wallpaper3 ?? string.Empty))))),
                new XElement("streamDeckServer",
                    StreamDeckServer.Nodes.Select(n =>
                        new XElement("node",
                            new XAttribute("id", n.Id ?? string.Empty),
                            new XAttribute("actionPress", n.ActionPress ?? string.Empty),
                            new XAttribute("argPress", n.ArgPress ?? string.Empty),
                            new XAttribute("actionHold", n.ActionHold ?? string.Empty),
                            new XAttribute("argHold", n.ArgHold ?? string.Empty))))));

        doc.Save(path);
    }

    private static int ParseInt(string? value)
    {
        return int.TryParse(value, out var i) ? i : 0;
    }
}

public sealed class WallpaperSection
{
    public string DefaultWallpaperPath { get; set; } = string.Empty;
    public int Display1 { get; set; }
    public int Display2 { get; set; }
    public int Display3 { get; set; }
    public string FolderPath { get; set; } = string.Empty;
    public BindingList<WallpaperTriplet> Triplets { get; set; } = new();
}

public sealed class WallpaperTriplet
{
    public int Id { get; set; }
    public string Wallpaper1 { get; set; } = string.Empty;
    public string Wallpaper2 { get; set; } = string.Empty;
    public string Wallpaper3 { get; set; } = string.Empty;
}

public sealed class StreamDeckSection
{
    public BindingList<StreamDeckNode> Nodes { get; set; } = new();
}

public sealed class StreamDeckNode
{
    public string Id { get; set; } = string.Empty;
    public string ActionPress { get; set; } = string.Empty;
    public string ArgPress { get; set; } = string.Empty;
    public string ActionHold { get; set; } = string.Empty;
    public string ArgHold { get; set; } = string.Empty;
}
