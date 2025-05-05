/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Config.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Image.h>
#include <SFML/Graphics/Texture.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <sys/types.h>

const sfUint8 *pixels_from_texture_col(sfTexture *texture, uint col)
{
    sfImage *img = sfTexture_copyToImage(texture);
    const sfUint8 *pixels = sfImage_getPixelsPtr(img);
    sfVector2u size = sfImage_getSize(img);

    sfImage_destroy(img);
    return pixels + (col * size.y * 4);
}
