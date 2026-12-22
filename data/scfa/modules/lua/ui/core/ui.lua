-- The engine's declarative interface layer, first step. A dialog is written as a table of what it holds and where each
-- piece sits, instead of code that makes each control and sets its edges:
--
--   UI.Dialog(root, { width = 520, height = 220, children = {
--       { 'title', text = 'Use the preset', at = { left = 26, top = 22 } },
--       { 'paragraph', text = body, size = 14, color = C.muted, at = { left = 26, right = 26, top = 64 } },
--       { 'button', id = 'yes', label = 'Use', kind = 'primary', width = 200, at = { right = 26, bottom = 22 },
--           onClick = function(dialog) dialog:Close() end },
--       { 'button', label = 'Cancel', width = 120, at = { leftOf = 'yes', gap = 12, bottom = 22 },
--           onClick = function(dialog) dialog:Close() end },
--   } })
--
-- Each node is made by the launcher's theme (theme.lua), so it looks as the same control made by hand. `at` holds
-- layout units (scaled by the UI scale as LayoutHelpers does): left, top, right and bottom are distances from the
-- parent's edges; topFromBottom puts the node's top that far above the parent's bottom; leftOf / rightOf = id puts the
-- node's right (left) edge `gap` units from that node's left (right); below = id puts its top `gap` units under that
-- node; alignLeft = id and alignTop = id give it that node's left or top; centerX = n centres it across the parent, n units right of the
-- middle. topAbove = id puts its top `gap` units above that node's top, bottomAbove = id its bottom `gap` units above
-- that node's top, centerYOn = id centres it on that node's middle. A relation can carry its own gap: rightOf =
-- { 'yours', 16 }; alignLeft and alignTop take one as an offset ({ 'body', 60 } is 60 units right of its left), alignRight
-- and alignBottom put the edge on that node's right or bottom (less the offset), centerIn = id centres it on that node.
-- width and height in `at` size the node in units. A node may name one made after it: every node is made first, then placed. A text node's style names an entry of Styles (its size, colour and
-- boldness), which size, color and bold in the node override. A 'custom' node runs make(parent, dialog) at its place in
-- the list, for what the kinds don't cover. A 'list' node is the launcher's list (Widgets.VirtualList): its columns,
-- items, onPick(item, dialog) and opts as VirtualList takes them, placed by `at` like any node (give it left, right,
-- top and bottom, or a height); dialog.nodes[id]:SetItems(items) fills it again later. Later steps solve this layout
-- in the engine. A 'group' node is an empty control holding its own children, placed inside it (fill = true sizes it from
-- its edges; hit = true lets it take the mouse); a 'tabs' node is the launcher's tab row (tabs = { {key, label}, ... },
-- onPick(key, dialog)); a 'loader' node is the theme's spinner; 'caption' is the theme's small capitals over a field,
-- 'checkbox' its check box (label, onToggle(dialog, ...)).

local LayoutHelpers = import('/lua/maui/layouthelpers.lua')
local Group = import('/lua/maui/group.lua').Group
local Theme = import('/scfa/modules/lua/ui/launcher/theme.lua')
local Widgets = import('/scfa/modules/lua/ui/launcher/widgets.lua')

local Scale = Theme.Scale
local C = Theme.Colors

--- Text styles by name: what a text node draws with unless it says otherwise.
Styles = {
    title = { size = 16, color = C.text },
    body = { size = 13, color = C.text },
    muted = { size = 13, color = C.muted },
    warn = { size = 13, color = C.warn },
    key = { size = 28, color = C.gold, bold = true },
}

-- The node's size, colour and boldness: its own, else its style's.
local function Look(spec)
    local style = spec.style and Styles[spec.style] or {}
    local bold = spec.bold
    if bold == nil then
        bold = style.bold
    end
    return spec.size or style.size, spec.color or style.color, bold
end

-- What a node kind makes on `parent`; texts that wrap or are cut get their text once they are placed (Place).
local kinds = {
    title = function(parent, spec)
        local size, color = Look(spec)
        return Theme.Title(parent, spec.text or '', size or 16, color)
    end,
    label = function(parent, spec)
        local size, color, bold = Look(spec)
        return Theme.Text(parent, spec.text or '', size or 13, color, bold)
    end,
    text = function(parent, spec)
        local size, color, bold = Look(spec)
        return Theme.Cell(parent, size or 13, color, bold)
    end,
    paragraph = function(parent, spec)
        local size, color = Look(spec)
        local paragraph = Theme.Paragraph(parent, size or 13, color)
        paragraph.maxLines = spec.maxLines
        return paragraph
    end,
    custom = function(parent, spec, dialog)
        return spec.make(parent, dialog)
    end,
    button = function(parent, spec, dialog)
        local onClick = spec.onClick
        return Theme.Button(parent, spec.label or '', function()
            if onClick then
                onClick(dialog)
            end
        end, spec.kind, { width = spec.width, height = spec.height, icon = spec.icon, caps = spec.caps, size = spec.textSize })
    end,
    list = function(parent, spec, dialog)
        local onPick = spec.onPick
        local list = Widgets.VirtualList(parent, spec.columns or {}, function(item)
            if onPick then
                onPick(item, dialog)
            end
        end, spec.opts)
        if spec.height then
            LayoutHelpers.SetHeight(list, spec.height)
        end
        if spec.items then
            list:SetItems(spec.items)
        end
        return list
    end,
    -- a hairline across its place (give it left and right): spec.color, the theme's line colour otherwise
    rule = function(parent, spec)
        local rule = Theme.Rect(parent, spec.color or C.line)
        rule:DisableHitTest()
        rule.Height:Set(1)
        rule.Width:Set(function() return rule.Right() - rule.Left() end)
        return rule
    end,
    -- a scrolling document of blocks (Widgets.TextView), as large as its four edges
    document = function(parent, spec)
        local document = Widgets.TextView(parent)
        document.Width:Set(function() return document.Right() - document.Left() end)
        document.Height:Set(function() return document.Bottom() - document.Top() end)
        return document
    end,
    caption = function(parent, spec)
        return Theme.Caption(parent, spec.text or '', spec.color)
    end,
    checkbox = function(parent, spec, dialog)
        local onToggle = spec.onToggle
        return Theme.Checkbox(parent, spec.label or '', function(...)
            if onToggle then
                onToggle(dialog, unpack(arg))
            end
        end)
    end,
    group = function(parent, spec)
        local group = Group(parent)
        if not spec.hit then
            group:DisableHitTest()
        end
        return group
    end,
    tabs = function(parent, spec, dialog)
        local onPick = spec.onPick
        return Widgets.Tabs(parent, spec.tabs or {}, function(key)
            if onPick then
                onPick(key, dialog)
            end
        end)
    end,
    loader = function(parent, spec)
        return Theme.Loader(parent, spec.color, spec.small)
    end,
    field = function(parent, spec, dialog)
        local field = Theme.TextField(parent, spec.width, spec.hint, spec.icon, spec.maxChars)
        if spec.onEnter then
            field.edit.OnEnterPressed = function(self, value)
                spec.onEnter(dialog, value)
                return true
            end
        end
        return field
    end,
}

-- Sets the edges `at` names, relative to `parent` and to nodes made before this one.
local function Place(control, parent, at, nodes)
    if not at then
        return
    end
    local function Node(id)
        local node = nodes[id]
        if not node then
            error('ui.lua: no node "' .. tostring(id) .. '" before this one', 3)
        end
        return node
    end
    -- a relation's node and gap: an id (the shared gap) or { id, gap }
    local function Rel(value)
        if type(value) == 'table' then
            return Node(value[1]), value[2] or 0
        end
        return Node(value), at.gap or 0
    end
    -- an alignment's node and offset: an id (none) or { id, offset }
    local function Offset(value)
        if type(value) == 'table' then
            return Node(value[1]), value[2] or 0
        end
        return Node(value), 0
    end
    if at.left then
        LayoutHelpers.AtLeftIn(control, parent, at.left)
    elseif at.alignLeft then
        local node, offset = Offset(at.alignLeft)
        control.Left:Set(function() return node.Left() + Scale(offset) end)
    elseif at.rightOf then
        local node, gap = Rel(at.rightOf)
        control.Left:Set(function() return node.Right() + Scale(gap) end)
    elseif at.centerX then
        LayoutHelpers.AtHorizontalCenterIn(control, parent, at.centerX ~= 0 and at.centerX or nil)
    end
    if at.top then
        LayoutHelpers.AtTopIn(control, parent, at.top)
    elseif at.topFromBottom then
        local fromBottom = at.topFromBottom
        control.Top:Set(function() return parent.Bottom() - Scale(fromBottom) end)
    elseif at.below then
        local node, gap = Rel(at.below)
        control.Top:Set(function() return node.Bottom() + Scale(gap) end)
    elseif at.alignTop then
        local node, offset = Offset(at.alignTop)
        control.Top:Set(function() return node.Top() + Scale(offset) end)
    elseif at.topAbove then
        local node, gap = Rel(at.topAbove)
        control.Top:Set(function() return node.Top() - Scale(gap) end)
    elseif at.centerYOn then
        LayoutHelpers.AtVerticalCenterIn(control, (Rel(at.centerYOn)))
    end
    if at.right then
        LayoutHelpers.AtRightIn(control, parent, at.right)
    elseif at.leftOf then
        local node, gap = Rel(at.leftOf)
        control.Right:Set(function() return node.Left() - Scale(gap) end)
    elseif at.alignRight then
        local node, offset = Offset(at.alignRight)
        control.Right:Set(function() return node.Right() - Scale(offset) end)
    end
    if at.bottom then
        LayoutHelpers.AtBottomIn(control, parent, at.bottom)
    elseif at.bottomAbove then
        local node, gap = Rel(at.bottomAbove)
        control.Bottom:Set(function() return node.Top() - Scale(gap) end)
    elseif at.alignBottom then
        local node, offset = Offset(at.alignBottom)
        control.Bottom:Set(function() return node.Bottom() - Scale(offset) end)
    end
    if at.centerIn then
        LayoutHelpers.AtCenterIn(control, (Rel(at.centerIn)))
    end
    if at.width then
        LayoutHelpers.SetWidth(control, at.width)
    end
    if at.height then
        LayoutHelpers.SetHeight(control, at.height)
    end
end

local DialogClass = {}
DialogClass.__index = DialogClass

--- Closes the dialog (its cover and all it holds).
function DialogClass:Close()
    if self.cover and not IsDestroyed(self.cover) then
        self.cover:Destroy()
    end
end

-- Makes the nodes of `children` on `parent` and those of their groups, in their order, into `made`.
local function Make(parent, children, dialog, nodes, made)
    for _, spec in children do
        local kind = spec[1] or spec.kind
        local make = kinds[kind]
        if not make then
            error('ui.lua: no node kind "' .. tostring(kind) .. '"', 3)
        end
        local control = make(parent, spec, dialog)
        if spec.id and control then
            nodes[spec.id] = control
        end
        table.insert(made, { spec = spec, kind = kind, control = control, parent = parent })
        if kind == 'group' and spec.children then
            Make(control, spec.children, dialog, nodes, made)
        end
    end
end

--- Makes the nodes of `children` on `parent`, in their order, and returns them by id. `dialog` is what button and
--- field handlers get.
function Build(parent, children, dialog)
    local nodes = dialog and dialog.nodes or {}
    local made = {}
    Make(parent, children, dialog, nodes, made)
    for _, entry in made do
        local spec, kind, control = entry.spec, entry.kind, entry.control
        if control then -- a custom node may make nothing to place
            Place(control, entry.parent, spec.at, nodes)
            if kind == 'group' and spec.fill then
                Theme.SizeFromEdges(control)
            end
        end
        if (kind == 'text' or kind == 'paragraph') and spec.text then
            control:SetText(spec.text)
        end
        if kind == 'field' and spec.focus then
            control.edit:AcquireFocus()
        end
    end
    return nodes
end

--- A dialog over `root` (Widgets.Modal: a dimmed cover and a framed panel in the middle, shown with the engine's
--- transition) holding `spec.children`; spec.width and spec.height in units, spec.modal Modal's options. Returns the
--- cover, as Modal does, and the dialog: dialog.nodes by id, dialog:Close().
function Dialog(root, spec)
    local cover = Widgets.Modal(root, spec.width, spec.height, spec.modal)
    local dialog = setmetatable({ cover = cover, panel = cover.panel, nodes = {} }, DialogClass)
    Build(cover.panel, spec.children or {}, dialog)
    return cover, dialog
end
