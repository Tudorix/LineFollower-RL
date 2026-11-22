using UnityEngine;

public class SenzorRaycast : MonoBehaviour
{
    RaycastHit hit;
    public Texture2D trackTexture;

    // Update is called once per frame
    void Update()
    {
        if(Physics.Raycast(transform.position, transform.TransformDirection(Vector3.down),out hit, 20f))
        {
            Vector2 uv = hit.textureCoord;
            Color pixelColor = trackTexture.GetPixelBilinear(uv.x, uv.y);
            float brightness = (pixelColor.r + pixelColor.g + pixelColor.b) / 3f;

            if (brightness < 0.5f)
            {
                Debug.Log("BLACK");
            }
            else
            {
                Debug.Log("WHITE");
            }
        }
        else
        {
            Debug.Log("Not Hit");
        }
    }
}
