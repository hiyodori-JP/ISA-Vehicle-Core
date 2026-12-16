//! Drawing primitives accept final canvas coordinates. Labels use widget coordinates.
class ISA_VC_Canvas
{
	static PolygonDrawCommand Rect(float left, float top, float right, float bottom, int colour)
	{
		PolygonDrawCommand cmd = new PolygonDrawCommand();
		cmd.m_iColor = colour;
		cmd.m_Vertices = {left, top, right, top, right, bottom, left, bottom};
		return cmd;
	}

	static LineDrawCommand Line(float x0, float y0, float x1, float y1, int colour, float width)
	{
		LineDrawCommand cmd = new LineDrawCommand();
		cmd.m_iColor = colour;
		cmd.m_fWidth = width;
		cmd.m_Vertices = {x0, y0, x1, y1};
		return cmd;
	}
}

//! One pool per panel. Begin and Finish bracket a frame. The root owns the widgets.
class ISA_VC_Labels
{
	protected ref array<TextWidget> m_aWidgets = {};
	protected int m_iUsed;

	void Begin()
	{
		m_iUsed = 0;
	}

	void Draw(WorkspaceWidget workspace, Widget root, ResourceName font, float x, float y, string text,
		int colour, int size, float alignX = 0, float alignY = 0, int layer = 0)
	{
		if (m_iUsed >= m_aWidgets.Count())
		{
			int flags = WidgetFlags.VISIBLE | WidgetFlags.IGNORE_CURSOR | WidgetFlags.NOFOCUS;
			TextWidget created = TextWidget.Cast(workspace.CreateWidget(WidgetType.TextWidgetTypeID, flags, Color.FromInt(colour), 1, root));
			if (!created)
				return;
			FrameSlot.SetAnchorMin(created, 0, 0);
			FrameSlot.SetAnchorMax(created, 0, 0);
			FrameSlot.SetSizeToContent(created, true);
			created.SetFont(font);
			if (layer != 0)
				created.SetZOrder(layer);
			m_aWidgets.Insert(created);
		}
		TextWidget widget = m_aWidgets[m_iUsed];
		m_iUsed++;
		widget.SetText(text);
		widget.SetExactFontSize(size);
		widget.SetColorInt(colour);
		widget.SetVisible(true);
		FrameSlot.SetAlignment(widget, alignX, alignY);
		FrameSlot.SetPos(widget, x, y);
	}

	void Finish()
	{
		for (int i = m_iUsed; i < m_aWidgets.Count(); i++)
			m_aWidgets[i].SetVisible(false);
	}

	void Clear()
	{
		m_iUsed = 0;
		m_aWidgets.Clear();
	}
}
