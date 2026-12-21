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
-- parent's edges; leftOf / rightOf = id puts the node's right (left) edge `gap` units from that node's left (right);
-- below = id puts its top `gap` units under that node. Later steps solve this layout in the engine.

local LayoutHelpers = import('/lua/maui/layouthelpers.lua')
local Theme = import('/scfa/modules/lua/ui/launcher/theme.lua')
local Widgets = import('/scfa/modules/lua/ui/launcher/widgets.lua')

local Scale = Theme.Scale

-- What a node kind makes on `parent`; texts that wrap or are cut get their text once they are placed (Place).
local kinds = {
    title = function(parent, spec)
        return Theme.Title(parent, spec.text or '', spec.size or 16, spec.color)
    end,
    text = function(parent, spec)
        return Theme.Cell(parent, spec.size or 13, spec.color, spec.bold)
    end,
    paragraph = function(parent, spec)
        local paragraph = Theme.Paragraph(parent, spec.size or 13, spec.color)
        paragraph.maxLines = spec.maxLines
        return paragraph
    end,
    button = function(parent, spec, dialog)
        local onClick = spec.onClick
        return Theme.Button(parent, spec.label or '', function()
            if onClick then
                onClick(dialog)
            end
        end, spec.kind, { width = spec.width, height = spec.height, icon = spec.icon, caps = spec.caps, size = spec.textSize })
    end,
    field = function(parent, spec, dialog)
        local field = Theme.TextField(parent, spec.width, spec.hint, spec.icon, spec.maxChars)
        if spec.onEnter then
            field.edit.OnEnterPressed = function(self, value)
                spec.onEnter(dialog)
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
    local gap = at.gap or 0
    if at.left then
        LayoutHelpers.AtLeftIn(control, parent, at.left)
    elseif at.rightOf then
        local node = Node(at.rightOf)
        control.Left:Set(function() return node.Right() + Scale(gap) end)
    end
    if at.top then
        LayoutHelpers.AtTopIn(control, parent, at.top)
    elseif at.below then
        local node = Node(at.below)
        control.Top:Set(function() return node.Bottom() + Scale(gap) end)
    end
    if at.right then
        LayoutHelpers.AtRightIn(control, parent, at.right)
    elseif at.leftOf then
        local node = Node(at.leftOf)
        control.Right:Set(function() return node.Left() - Scale(gap) end)
    end
    if at.bottom then
        LayoutHelpers.AtBottomIn(control, parent, at.bottom)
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

--- Makes the nodes of `children` on `parent`, in their order, and returns them by id. `dialog` is what button and
--- field handlers get.
function Build(parent, children, dialog)
    local nodes = dialog and dialog.nodes or {}
    for _, spec in children do
        local kind = spec[1] or spec.kind
        local make = kinds[kind]
        if not make then
            error('ui.lua: no node kind "' .. tostring(kind) .. '"', 2)
        end
        local control = make(parent, spec, dialog)
        Place(control, parent, spec.at, nodes)
        if (kind == 'text' or kind == 'paragraph') and spec.text then
            control:SetText(spec.text)
        end
        if kind == 'field' and spec.focus then
            control.edit:AcquireFocus()
        end
        if spec.id then
            nodes[spec.id] = control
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
