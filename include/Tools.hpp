#ifndef ZR_TOOLS_HPP
#define ZR_TOOLS_HPP
#include "Common.hpp"
#include "Usings.hpp"
#include "components/Actionable.hpp"
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/System/Vector2.hpp>
class Tools
{
  public:
    static const int TILE_SIZE = 32;
    static void drawText(const std::string &text, unsigned int size, const sf::Vector2f &where,
                         sf::RenderTarget &target)
    {
        sf::Font font;
        if (font.loadFromMemory(fontArmyData, fontArmyDataSize))
        {
            sf::Text textDrawn(text, font);
            textDrawn.setPosition(where);
            textDrawn.setCharacterSize(size);
            target.draw(textDrawn);
        }
    }
    static void drawLine(const ::Vec2f &vec, const ::Vec2f where, const sf::Color &color, sf::RenderTarget &target,
                         float rotation = 0.f, const ::Vec2f &origin = {0.f, 0.f})
    {

        sf::VertexArray line(sf::Lines, 2);

        line[0].position = where;
        line[1].position = where + vec;

        line[0].color = color;
        line[1].color = color;

        sf::RenderStates state;

        sf::Transform transform;
        transform.rotate(sf::radians(rotation), origin);
        state.transform = transform;

        target.draw(line, state);
    }
    static std::vector<sf::FloatRect> createAnimation(unsigned int frames, sf::Vector2f frameSize, float vertOffset)
    {
        std::vector<sf::FloatRect> animation;
        for (unsigned int i{0}; i < frames; ++i)
        {
            animation.push_back(sf::FloatRect({(float)i * frameSize.x, vertOffset}, frameSize));
        }
        return animation;
    }
    static sf::Vector2f convertToVFloat(const sf::Vector2i &vector2i)
    {
        return {(float)vector2i.x, (float)vector2i.y};
    }
    static bool segmentIntersects(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4)
    {
        float tn = (x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4);
        float td = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

        float un = (x1 - x3) * (y1 - y2) - (y1 - y3) * (x1 - x2);
        float ud = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

        return (tn > 0.f && td > 0.f && tn <= td) ||
               (tn < 0.f && td < 0.f && tn >= td) && (un > 0.f && ud > 0.f && un <= ud) ||
               (un < 0.f && ud < 0.f && un >= ud);
    }
    static void vectorToString(const std::string &pName, const sf::Vector2f &pVector)
    {
        std::cout << pName << " : (" << pVector.x << "," << pVector.y << ")" << std::endl;
    }
    static int globalToTile(float global)
    {
        return (int)(global / Tools::TILE_SIZE);
    }
    static float tileToGlobal(int tile)
    {
        return tile * Tools::TILE_SIZE;
    }
    static float globalToTileToGlobal(float global)
    {
        return tileToGlobal(globalToTile(global));
    }
    static sf::Packet preparePacket(const std::string &destinationIp, unsigned short destinationPort)
    {
        sf::Packet packet;
        sf::IpAddress server = {destinationIp};
        unsigned short port = destinationPort;

        return packet;
    }
    static std::bitset<5> actionsToBitset(const std::map<Actionable::Action, bool> &actions)
    {
        std::bitset<5> binaryRepresentation;
        unsigned short rank = 0;

        for (auto it = actions.begin(); it != actions.end(); ++it)
        {
            binaryRepresentation.set(rank, it->second);
            rank++;
        }
        return binaryRepresentation;
    }
    static int64_t currentTimestamp()
    {
        // Obtenir le timestamp courant en millisecondes depuis l'époque (1er janvier 1970)
        auto currentTime = std::chrono::system_clock::now();
        //        auto currentTimeMicro = std::chrono::time_point_cast<std::chrono::milliseconds>(currentTime);
        return currentTime.time_since_epoch().count();
    }
    static std::string uuidFromTimestamp()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<unsigned char> dis(0, 255);

        auto now = std::chrono::high_resolution_clock::now();
        auto timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();

        std::array<unsigned char, 16> uuid;
        for (int i = 0; i < 8; i++)
        {
            uuid[i] = static_cast<unsigned char>((timestamp >> ((7 - i) * 8)) & 0xFF);
        }
        for (int i = 8; i < 16; i++)
        {
            uuid[i] = dis(gen);
        }

        // Set version number
        uuid[6] &= 0x0F;
        uuid[6] |= 0x10;

        // Set variant
        uuid[8] &= 0x3F;
        uuid[8] |= 0x80;

        std::stringstream ss;
        ss << std::hex << std::setfill('0');

        for (int i = 0; i < 16; i++)
        {
            ss << std::setw(2) << static_cast<unsigned>(uuid[i]);
            if (i == 3 || i == 5 || i == 7 || i == 9)
            {
                ss << '-';
            }
        }

        return ss.str();
    }
};

#endif
