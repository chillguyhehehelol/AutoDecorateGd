// Agrega estos métodos dentro de la clase AutoDecoratorEditorUI

std::vector<int> getDecoIDs(std::string const& style) {
    if (style == "Glow")    return {1, 2};
    if (style == "Modern")  return {3, 4};
    if (style == "Cyber")   return {5, 6};
    if (style == "Minimal") return {7};
    return {1};
}

void decorateSelected(std::string const& style) {
    if (!m_selectedObjects || m_selectedObjects->count() == 0) {
        FLAlertLayer::create("AutoDecorator", "Primero selecciona objetos en el editor.", "OK")->show();
        return;
    }

    auto ids = getDecoIDs(style);
    size_t i = 0;
    int added = 0;

    CCObject* obj;
    CCARRAY_FOREACH(m_selectedObjects, obj) {
        auto target = static_cast<GameObject*>(obj);
        CCPoint base = target->getPosition();

        int id = ids[i % ids.size()];
        i++;

        auto deco = m_editorLayer->createObject(id, base + ccp(0, 30));
        if (deco) {
            m_editorLayer->addToSection(deco);
            added++;
        }
    }

    FLAlertLayer::create(
        "AutoDecorator",
        ("Decoraciones agregadas: <cy>" + std::to_string(added) + "</c>").c_str(),
        "OK"
    )->show();
}

void saveStyle(std::string style) {
    Mod::get()->setSavedValue<std::string>("selected-style", style);
    decorateSelected(style);
}
