using Unity.Netcode;
using UnityEngine;

namespace Fantasy.Networking
{
    public class NGOConfig : MonoBehaviour
    {
        public void StartHost()
        {
            NetworkManager.Singleton?.StartHost();
        }

        public void StartClient()
        {
            NetworkManager.Singleton?.StartClient();
        }

        public void StartServer()
        {
            NetworkManager.Singleton?.StartServer();
        }
    }
}