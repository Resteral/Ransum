using Unity.Netcode;

namespace Fantasy.Networking
{
    public class ServerAuthorityGate : NetworkBehaviour
    {
        [ServerRpc(RequireOwnership = false)]
        public void ServerMineRequestServerRpc(string mineId)
        {
            // Server-side validation and state update
            MineResultClientRpc(/* loot/state */);
        }

        [ClientRpc]
        void MineResultClientRpc(/* params */)
        {
            // Update clients
        }
    }
}